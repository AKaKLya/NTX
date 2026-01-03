Texture2D rampTex : register(t0);
SamplerState sampLinear : register(s0);

cbuffer LightCBuf : register(b0)
{
    float4 LightColor; // RGB: 光源颜色, A: 光源强度
    float3 LightPos; // 光源位置（世界空间）
    float GrayLerp;
};

cbuffer ObjectCBuf : register(b1)
{
    float3 materialColor; // 材质颜色
    float specularIntensity; // 镜面反射强度
    float specularPower; // 镜面反射幂
};

float4 main(float3 worldPos : Position, float3 n : Normal, float2 tc : Texcoord) : SV_Target
{
    float3 L = normalize(LightPos - worldPos);
    float N = dot(n, L);
    float E = saturate((N * 0.5) + 0.5);
    
    float2 RampUV = float2(E, 0.5f);
    float4 rampColor = rampTex.Sample(sampLinear, RampUV);
    rampColor.a = 1.f;
    float4 FianlColor = float4((worldPos.r), (worldPos.g), abs(worldPos.b),1.0);
    
    float luminance = dot(rampColor.rgb, float3(0.299, 0.587, 0.114)); // 标准亮度公式
    float4 grayscale = float4(luminance, luminance, luminance, rampColor.a);
    float R = lerp(grayscale.r, rampColor.r, GrayLerp);
    float G = lerp(grayscale.g, rampColor.g, GrayLerp);
    float B = lerp(grayscale.b, rampColor.b, GrayLerp);

    float4 FianlLightColor = float4(R,G,B,1.f) * LightColor;
    return FianlLightColor;
}