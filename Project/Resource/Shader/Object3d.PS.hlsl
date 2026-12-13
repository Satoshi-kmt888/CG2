#include "Object3D.hlsli"

struct PixelShaderOutput
{
    float32_t4 color : SV_TARGET0;
};

struct Material
{
    float32_t4 color;
    int32_t lightType;
    float32_t4x4 uvTransform;
    float32_t shininess;
};
ConstantBuffer<Material> gMaterial : register(b0);

struct DirectionalLight
{
    float32_t4 color;
    float32_t3 direction;
    float intensity;
};
ConstantBuffer<DirectionalLight> gDirectionalLight : register(b1);

struct Camera
{
    float32_t3 worldPosition;
};
ConstantBuffer<Camera> gCamera : register(b2);

Texture2D<float32_t4> gTexture : register(t0);
SamplerState gSampler : register(s0);

PixelShaderOutput main(VertexShaderOutput input)
{
    float4 transformedUV = mul(float32_t4(input.texcoord, 0.0f, 1.0f), gMaterial.uvTransform);
    float32_t4 textureColor = gTexture.Sample(gSampler, transformedUV.xy);
    
    if (textureColor.a <= 0.0f)
    {
        discard;
    }
    
    PixelShaderOutput output;
    
    float cos = 0.0f;
    float NdotL = dot(normalize(input.normal), -gDirectionalLight.direction);
    
    switch (gMaterial.lightType)
    {
        case 0:
            output.color = gMaterial.color * textureColor;
            break;
        
        case 1:
        {
                cos = saturate(NdotL);
                break;
            }
        case 2:
        {
                cos = pow(NdotL * 0.5f + 0.5f, 2.0f);
                break;
            }
    }
    
    if (gMaterial.lightType == 0)
    {
        output.color = gMaterial.color * textureColor;
    }
    else
    {
        //拡散反射
        float32_t3 diffuse = gMaterial.color.rgb * textureColor.rgb * gDirectionalLight.color.rgb * cos * gDirectionalLight.intensity;
        float32_t3 specular = { 0.0f, 0.0f, 0.0f };
        if (NdotL > 0.0f)
        {
            float32_t3 toEye = normalize(gCamera.worldPosition - input.worldPosition);
            float32_t3 reflectLight = reflect(gDirectionalLight.direction, normalize(input.normal));
            float RdotE = dot(reflectLight, toEye);
            float specularPow = pow(saturate(RdotE), gMaterial.shininess);
    
            //鏡面反射
            specular = gDirectionalLight.color.rgb * gDirectionalLight.intensity * specularPow * float32_t3(1.0f, 1.0f, 1.0f); //物体の鏡面反射色(materialで設定できると良い)
        }
        //最終的なカラー
        output.color.rgb = diffuse + specular; //拡散反射+鏡面反射
        output.color.a = gMaterial.color.a * textureColor.a;
    }
    
    if (output.color.a <= 0.0f)
    {
        discard;
    }
    
    return output;
}