
#define TEX_WIDTH 9 // log2(512) = 9 | This is the default of Atlas() constructor but can be changed has per need.
#define SLUG_INDIRECTION_SIZE 32u // Matching slughorn::Atlas::INDIRECTION_SIZE



uint slug_CalcRootCode(float y1, float y2, float y3) {
    uint i1 = bit_cast<uint>(y1) >> 31U;
    uint i2 = bit_cast<uint>(y2) >> 30u;
    uint i3 = bit_cast<uint>(y3) >> 29u;

    uint shift = (i2 & 2u) | (i1 & ~2u);
    shift = (i3 & 4u) | (shift & ~4u);

    return ((0x2E74u >> shift) & 0x0101u);
}


float2 slug_solveRoots(float a, float b, float c){
    float disc = b * b - a * c;
    float d = sqrt(max(disc, 0.0));
    float q = b >= 0.0 ? b + d : b - d;
    float tFar = q / a;
    float tNear = disc > 0.0 ? c / q : tFar;
    return b >= 0.0 ? float2(tNear, tFar) : float2(tFar, tNear);
}

float2 slug_SolveHorizPoly(float4 p12, float2 p3) {
    float2 a = p12.xy - p12.zw * 2.0 + p3;
    float2 b = p12.xy - p12.zw;
    float rb = 0.5 / b.y;
    float2 t = slug_solveRoots(a.y, b.y, p12.y);
    float t1 = t.x;
    float t2 = t.y;
    if (abs(a.y) < 1.0 / 65536.0) {
        t1 = p12.y * rb;
        t2 = t1;
    }
    return float2(
        (a.x * t1 - b.x * 2.0) * t1 + p12.x,
        (a.x * t2 - b.x * 2.0) * t2 + p12.x
    );
}

float2 slug_SolveVertPoly(float4 p12, float2 p3) {
    float2 a = p12.xy - p12.zw * 2.0 + p3;
    float2 b = p12.xy - p12.zw;
    float rb = 0.5 / b.x;
    float2 t = slug_solveRoots(a.x, b.x, p12.x);
    float t1 = t.x;
    float t2 = t.y;
    if (abs(a.x) < 1.0 / 65536.0) {
        t1 = p12.x * rb;
        t2 = t1;
    }
    return float2(
        (a.y * t1 - b.y * 2.0) * t1 + p12.y,
        (a.y * t2 - b.y * 2.0) * t2 + p12.y
    );
}

int2 slug_CalcBandLoc(int2 glyphLoc, uint offset) {
    int2 bandLoc = int2(glyphLoc.x + int(offset), glyphLoc.y);
    bandLoc.y += bandLoc.x >> TEX_WIDTH;
    bandLoc.x &= (1 << TEX_WIDTH) - 1;
    return bandLoc;
}

int2 slug_CalcCurveLoc(int2 curveLoc, int offset) {
    int2 loc = int2(curveLoc.x + offset, curveLoc.y);
    loc.y += loc.x >> TEX_WIDTH;
    loc.x &= (1 << TEX_WIDTH) - 1;
    return loc;
}

float slug_CalcCoverage(float xcov, float ycov, float xwgt, float ywgt) {
    float coverage = max(
        abs(xcov * xwgt + ycov * ywgt) / max(xwgt + ywgt, 1.0 / 65536.0),
        min(abs(xcov), abs(ycov))
    );
    return clamp(coverage, 0.0, 1.0);
}

int bufferload(int x, int y) {
    return y * TEX_WIDTH + x;
}

[[vk::binding(2, 0)]]
Buffer<float4> curveTexture;

[[vk::binding(3, 0)]]
Buffer<uint16_t2> bandTexture;

float4 slug_Render(float2 renderCoord, float4 bandTransform, int2 glyphLoc, int2 bandMax) {

    float2 emsPerPixel = fwidth(renderCoord);
    float2 pixelsPerEm = 1.0 / emsPerPixel;

    int qY = clamp(int(renderCoord.y * bandTransform.y + bandTransform.w), 0, SLUG_INDIRECTION_SIZE - 1);
    int qX = clamp(int(renderCoord.x * bandTransform.x + bandTransform.z), 0, SLUG_INDIRECTION_SIZE - 1);
    int bandY = int(bandTexture.Load(bufferload(glyphLoc.x + qY, glyphLoc.y)).x);
    int bandX = int(bandTexture.Load(bufferload(glyphLoc.x + SLUG_INDIRECTION_SIZE + qX, glyphLoc.y)).x);

    float xcov = 0.0;
    float xwgt = 0.0;

    uint2 hbandData = bandTexture.Load(bufferload(glyphLoc.x + 2 * SLUG_INDIRECTION_SIZE + bandY, glyphLoc.y)).xy;

    // return float4(int(hbandData.x) / 20.0f, 0, 0, 1);

    for (int ci = 0; ci < int(hbandData.x); ci++) {

        int2 hbandLoc = slug_CalcBandLoc(glyphLoc, hbandData.y + uint(ci));
        int2 curveLoc = int2(bandTexture.Load(bufferload(hbandLoc.x, hbandData.y)).xy);
        float4 p12 = curveTexture.Load(bufferload(curveLoc.x, curveLoc.y)) - float4(renderCoord, renderCoord);
        int2 curveCalLoc = slug_CalcCurveLoc(curveLoc, 1);
        float2 p3 = curveTexture.Load(bufferload(curveCalLoc.x, curveCalLoc.y)).xy - renderCoord;

        if (max(max(p12.x, p12.z), p3.x) * pixelsPerEm.x < -0.5) break;

        uint code = slug_CalcRootCode(p12.y, p12.w, p3.y);
        if (code != 0u) {
            float2 r = slug_SolveHorizPoly(p12, p3) * pixelsPerEm.x;
            if ((code & 1u) != 0u) {
                xcov += clamp(r.x + 0.5, 0.0, 1.0);
                xwgt = max(xwgt, clamp(1.0 - abs(r.x) * 2.0, 0.0, 1.0));
            }
            if (code > 1u) {
                xcov -= clamp(r.y + 0.5, 0.0, 1.0);
                xwgt = max(xwgt, clamp(1.0 - abs(r.y) * 2.0, 0.0, 1.0));
            }
        }

    }


    float ycov = 0.0;
    float ywgt = 0.0;

    uint2 vbandData = bandTexture.Load(bufferload(glyphLoc.x + 2 * SLUG_INDIRECTION_SIZE + bandMax.y + 1 + bandX, glyphLoc.y)).xy;

    for (int ci = 0; ci < int(vbandData.x); ci++) {

        int2 vbandLoc = slug_CalcBandLoc(glyphLoc, vbandData.y + uint(ci));
        int2 curveLoc = int2(bandTexture.Load(bufferload(vbandLoc.x, vbandLoc.y)).xy);
        float4 p12 = curveTexture.Load(bufferload(curveLoc.x, curveLoc.y)) - float4(renderCoord, renderCoord);
        int2 curveCalLoc = slug_CalcCurveLoc(curveLoc, 1);
        float2 p3 = curveTexture.Load(bufferload(curveCalLoc.x,curveCalLoc.y)).xy - renderCoord;

        if (max(max(p12.y, p12.w), p3.y) * pixelsPerEm.y < -0.5) break;

        uint code = slug_CalcRootCode(p12.x, p12.z, p3.x);
        if (code != 0u) {
            float2 r = slug_SolveVertPoly(p12, p3) * pixelsPerEm.y;
            if ((code & 1u) != 0u) {
                ycov -= clamp(r.x + 0.5, 0.0, 1.0);
                ywgt = max(ywgt, clamp(1.0 - abs(r.x) * 2.0, 0.0, 1.0));
            }
            if (code > 1u) {
                ycov += clamp(r.y + 0.5, 0.0, 1.0);
                ywgt = max(ywgt, clamp(1.0 - abs(r.y) * 2.0, 0.0, 1.0));
            }
        }
    }

    return slug_CalcCoverage(xcov, ycov, xwgt, ywgt) * float4(1,0,0,1);
}

struct VertexOutput {
    float4 sv_position : SV_Position;
    float4 color;
    float2 texCoord;
    float2 emcoord;
    nointerpolation float4 banding; // Band scale and offset, constant over glyph.
    nointerpolation float4 glyph;   // shape output
};

[shader("fragment")]
float4 fragMain(VertexOutput vin) : SV_Target {
    int2 glyphLoc = int2(vin.glyph.xy);
    int2 bandMax = int2(vin.glyph.zw);

    float4 fill = slug_Render(vin.texCoord, vin.banding, glyphLoc, bandMax);
    return fill;
    //return float4(vin.texCoord.x, vin.texCoord.y, 0, 1);
   // return float4(1, 0, 0, 1) * fill;
}