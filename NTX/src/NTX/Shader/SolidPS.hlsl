Texture2D tex;
SamplerState splr;

cbuffer ColorBuffer : register(b1)
{
    float4 color;
};

struct PSInput
{
    float3 worldPos : Position;
    float3 normal : Normal;
    float2 tc : Texcoord;
};

float4 main(PSInput input) : SV_Target
{
    float4 texColor = tex.Sample(splr, input.tc);
    clip(texColor.a < 0.1f ? -1 : 1); // 丢弃透明像素
    return color;
}