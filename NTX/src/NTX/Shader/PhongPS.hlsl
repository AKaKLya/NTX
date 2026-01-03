Texture2D DiffuseTex;
SamplerState sampLinear : register(s0);

cbuffer LightCBuf : register(b0)
{
    float4 LightColor; // RGB: 光源颜色, A: 光源强度
    float3 LightPos; // 光源位置（世界空间）
    float padding;
};

cbuffer ObjectCBuf : register(b1)
{
    float3 materialColor; // 材质颜色
    float specularIntensity; // 镜面反射强度
    float specularPower; // 镜面反射幂
};

float4 main(float3 worldPos : Position, float3 n : Normal, float2 tc : Texcoord) : SV_Target
{
    // 片段到光源的向量数据
    const float3 vToL = LightPos - worldPos;
    const float distToL = length(vToL);
    const float3 dirToL = vToL / distToL;
    
    // 简化的衰减（使用固定值，因为我们没有衰减参数）
    const float att = 1.0f / (1.0f + 0.1f * distToL + 0.01f * (distToL * distToL));
    
    // 漫反射强度 - 使用LightColor的RGB和A分量
    const float3 diffuse = LightColor.rgb * 10 * att * max(0.0f, dot(dirToL, n));
    
    
    // 简化的环境光（使用固定值）
    const float3 ambient = 0.1f * LightColor.rgb * LightColor.a;
    
    // 最终颜色 = (环境光 + 漫反射 + 镜面反射) * 材质颜色 * 漫反射纹理
    float4 DiffuseColor = DiffuseTex.Sample(sampLinear, tc);
    DiffuseColor.a = 1.0f;
    return float4(saturate((ambient + diffuse) * materialColor), 1.0f) * DiffuseColor;
}