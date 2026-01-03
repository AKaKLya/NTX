cbuffer CBuf : register(b0)
{
    matrix modelView;
    matrix modelViewProj;
    matrix modelInvTrans;
};

struct VSIn
{
    float3 pos : Position;
    float2 tex : TexCoord;
};

struct VSOut
{
    float4 pos : SV_Position;
    float2 tex : TexCoord;
};

VSOut main(VSIn input)
{
    VSOut output;
    output.pos = mul(float4(input.pos, 1.0f), modelViewProj);
    output.tex = input.tex;
    return output;
}