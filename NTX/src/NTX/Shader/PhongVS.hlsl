cbuffer CBuf
{
    matrix model;
    matrix modelViewProj;
    matrix modelInvTrans; // 模型-视图矩阵的逆转置，用于法线变换
};

struct VSOut
{
    float3 worldPos : Position;
    float3 normal : Normal;
    float2 tc : Texcoord;
    float4 pos : SV_Position;
};

VSOut main(float3 pos : Position, float3 n : Normal, float2 tc : Texcoord)
{
    VSOut vso;
    
    // 使用世界矩阵而不是模型-视图矩阵
    vso.worldPos = (float3) mul(float4(pos, 1.0f), model); // 需要传递世界矩阵
    
    // 世界空间法线变换
    vso.normal = mul(n, (float3x3) modelInvTrans);
    
    vso.pos = mul(float4(pos, 1.0f), modelViewProj);
    vso.tc = tc;
    return vso;
}