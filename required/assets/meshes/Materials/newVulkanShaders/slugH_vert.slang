struct VSInput {
    float3 pos; // vertex positions
    float3 tex; // bandTex X/Y | bandMax X/Y , i.e. shapeData
    // float4 emCoord; // emCoords x0 y0 x1 y1
    // float4 band; // bandScale X/Y | bandOffset X/Y
    float2 col; // Color
};

struct SlugUniformBuffer {
    float4 viewport;
};
[[vk::binding(3, 0)]]
ConstantBuffer<SlugUniformBuffer> slugBuffer;

struct SlugData {
    float4 tex;
    float4 emCoord;
    float4 band;
    float4 color;
};
[[vk::binding(4, 0)]]
StructuredBuffer<SlugData> atlasData;


[[vk::binding(5, 0)]]
StructuredBuffer<float4x4> posData;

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
VertexOutput vertMain(VSInput vinput, uint vertexID: SV_VertexID, uint instanceID: SV_InstanceID) {
    VertexOutput output;
    int atlasIndex = int(posData[instanceID][vertexID][3] + vertexID);
    output.emcoord = atlasData[atlasIndex].emCoord.xy;
    output.texCoord = atlasData[atlasIndex].emCoord.zw;
    output.banding = atlasData[atlasIndex].band;
    output.glyph = atlasData[atlasIndex].tex;

    float3 pos = float3(
        posData[instanceID][vertexID][0] * 12 + posData[instanceID][vertexID][2] * 12,
        1,
        posData[instanceID][vertexID][1] * 12,// + posData[instanceID][vertexID][2] * 12,// posData[instanceID][2][vertexID],
        
    );
    // output.sv_position = pos;
    float4 calPos = mul(ubo.proj, mul(ubo.view, mul(ubo.model, float4(pos,1.0f))));
    output.sv_position = calPos;

    return output;

}