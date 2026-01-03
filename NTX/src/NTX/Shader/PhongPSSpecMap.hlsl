Texture2D DiffuseTex;
Texture2D SpecTex;
SamplerState sampLinear : register(s0);

cbuffer LightCBuf : register(b0)
{
    float4 LightColor; // RGB: 光源颜色, A: 光源强度
    float3 LightPos; // 光源位置（世界空间）
    float padding;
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
    const float3 diffuse = LightColor.rgb * 3 * att * max(0.0f, dot(dirToL, n));
    
    // 反射光向量
    const float3 w = n * dot(vToL, n);
    const float3 r = w * 2.0f - vToL;
    
    // 从SpecTex获取镜面反射数据
    const float4 specularSample = SpecTex.Sample(sampLinear, tc);
    const float3 specularColorIntensity = specularSample.rgb;
    const float specularPower = specularSample.a;
    // 计算镜面反射强度
    const float3 specular = att * specularColorIntensity * pow(max(0.0f, dot(normalize(-r), normalize(worldPos))), specularPower);
    
    // 简化的环境光（使用固定值）
    const float3 ambient = saturate(LightColor.rgb * LightColor.a) * 0.2;
    
    // 最终颜色 = (环境光 + 漫反射 + 镜面反射) * 材质颜色 * 漫反射纹理
    float4 DiffuseColor = DiffuseTex.Sample(sampLinear, tc);
    DiffuseColor.a = 1.0f;
    return float4(saturate(ambient + diffuse + specular), 1.0f) * DiffuseColor;
}