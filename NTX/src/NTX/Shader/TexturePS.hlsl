Texture2D tex;

SamplerState splr;

cbuffer ObjectCBuf : register(b1)
{
    float3 materialColor; // 材质颜色
    float specularIntensity; // 镜面反射强度
    float specularPower; // 镜面反射幂
};

struct PSInput
{
    float4 Position : SV_Position;
    float2 texcoord : TexCoord;
};

float4 main(PSInput input) : SV_Target
{
    float4 TexColor = tex.Sample(splr, input.texcoord);
    clip(TexColor.a < 0.1f ? -1 :1);

    return TexColor;
}