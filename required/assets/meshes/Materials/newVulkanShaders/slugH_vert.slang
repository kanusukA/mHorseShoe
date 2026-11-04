struct VSInput {
    float4 pos; // vertex positions
    float4 tex; // bandTex X/Y | bandMax X/Y , i.e. shapeData
    float4 emCoord; // emCoords x0 y0 x1 y1
    float4 band; // bandScale X/Y | bandOffset X/Y
    float4 col; // Color
};

struct SlugUniformBuffer {
    float4 viewport;
};
[[vk::binding(3, 0)]]
ConstantBuffer<SlugUniformBuffer> slugBuffer;

struct UniformBuffer {
    float4x4 model;
    float4x4 view;
    float4x4 proj;
};
[[vk::binding(0, 0)]]
ConstantBuffer<UniformBuffer> ubo;

struct VertexOutput {
    float4 sv_position : SV_Position;
    float4 color;
    float2 texCoord;
    float2 emcoord;
    nointerpolation float4 banding; // Band scale and offset, constant over glyph.
    nointerpolation float4 glyph; // shape output
};

[shader("vertex")]
VertexOutput vertMain(VSInput vinput) {
    VertexOutput output;
    output.emcoord = vinput.emCoord.xy;
    output.texCoord = vinput.emCoord.zw;
    output.banding = vinput.band;
    output.glyph = vinput.tex;

    output.sv_position = mul(ubo.proj, mul(ubo.view, mul(ubo.model, vinput.pos)));

    return output;

}