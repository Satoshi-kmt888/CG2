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

struct PointLight
{
    float32_t4 color;
    float32_t3 position;
    float intensity;
    float radius;
    float decay;
};
ConstantBuffer<PointLight> gPointLight : register(b3);

struct SpotLight
{
    float32_t4 color;
    float32_t3 position;
    float32_t intensity;
    float32_t3 direction;
    float32_t distance;
    float32_t decay;
    float32_t cosAngle;
    float32_t cosFalloffStart;
};
ConstantBuffer<SpotLight> gSpotLight : register(b4);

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
    
    //ライトの向き
    float32_t3 pointLightDirection = normalize(input.worldPosition - gPointLight.position);
    float32_t3 spotLightDirectionOnSurface = normalize(input.worldPosition - gSpotLight.position);
    
    
    float cosDirectionalLight = 0.0f;
    float NdotLDirectionalLight = dot(normalize(input.normal), -gDirectionalLight.direction);
    
    float cosPointLight = 0.0f;
    float NdotLPointLight = dot(normalize(input.normal), -pointLightDirection);
    
    float cosSpotLight = 0.0f;
    float NdotLSpotLight = dot(normalize(input.normal), -spotLightDirectionOnSurface);
    
    switch (gMaterial.lightType)
    {
        case 0:
            output.color = gMaterial.color * textureColor;
            break;
        
        case 1:
        {
                cosDirectionalLight = saturate(NdotLDirectionalLight);
                cosPointLight = saturate(NdotLPointLight);
                cosSpotLight = saturate(NdotLSpotLight);
                break;
            }
        case 2:
        {
                cosDirectionalLight = pow(NdotLDirectionalLight * 0.5f + 0.5f, 2.0f);
                cosPointLight = pow(NdotLPointLight * 0.5f + 0.5f, 2.0f);
                cosSpotLight = pow(NdotLSpotLight * 0.5f + 0.5f, 2.0f);
                break;
            }
    }
    
    if (gMaterial.lightType == 0)
    {
        output.color = gMaterial.color * textureColor;
    }
    else
    {
        float32_t3 toEye = normalize(gCamera.worldPosition - input.worldPosition);
        float NdotH = 0.0f;
        float specularPow = 0.0f;
        float32_t3 halfVector = { 0.0f, 0.0f, 0.0f };
        
        //平行ライト
        //拡散反射
        float32_t3 diffuseDirectionalLight = gMaterial.color.rgb * textureColor.rgb * gDirectionalLight.color.rgb * cosDirectionalLight * gDirectionalLight.intensity;
        float32_t3 specularDirectionalLight = { 0.0f, 0.0f, 0.0f };
        if (NdotLDirectionalLight > 0.0f)
        {
            halfVector = normalize(-gDirectionalLight.direction + toEye);
            float NdotH = dot(normalize(input.normal), halfVector);
            float specularPow = pow(saturate(NdotH), gMaterial.shininess);
            //鏡面反射
            specularDirectionalLight = gDirectionalLight.color.rgb * gDirectionalLight.intensity * specularPow * float32_t3(1.0f, 1.0f, 1.0f); //物体の鏡面反射色(materialで設定できると良い)
        }
        
        //ポイントライト
        //減衰
        float32_t distance = length(gPointLight.position - input.worldPosition);
        float32_t attenuationFactor = pow(saturate(-distance / gPointLight.radius + 1.0f), gPointLight.decay);
        //拡散反射
        float32_t3 diffusePointLight = gMaterial.color.rgb * textureColor.rgb * gPointLight.color.rgb * cosPointLight * gPointLight.intensity * attenuationFactor;
        float32_t3 specularPointLight = { 0.0f, 0.0f, 0.0f };
        if (NdotLPointLight > 0.0f)
        {
            halfVector = normalize(-pointLightDirection + toEye);
            NdotH = dot(normalize(input.normal), halfVector);
            specularPow = pow(saturate(NdotH), gMaterial.shininess);
            //鏡面反射
            specularPointLight = gPointLight.color.rgb * gPointLight.intensity * specularPow * float32_t3(1.0f, 1.0f, 1.0f) * attenuationFactor;
        }
        
        //スポットライト
        //減衰
        distance = length(gSpotLight.position - input.worldPosition);
        attenuationFactor = pow(saturate(-distance / gSpotLight.distance + 1.0f), gSpotLight.decay);
        //フォールオフ
        float32_t cosAngle = dot(spotLightDirectionOnSurface, gSpotLight.direction);
        float32_t falloffFactor = saturate((cosAngle - gSpotLight.cosAngle) / (gSpotLight.cosFalloffStart - gSpotLight.cosAngle));
        //拡散反射
        float32_t3 diffuseSpotLight = gMaterial.color.rgb * textureColor.rgb * gSpotLight.color.rgb * cosSpotLight * gSpotLight.intensity * attenuationFactor * falloffFactor;
        float32_t3 specularSpotLight = { 0.0f, 0.0f, 0.0f };
        if (NdotLSpotLight > 0.0f)
        {
            halfVector = normalize(-spotLightDirectionOnSurface + toEye);
            NdotH = dot(normalize(input.normal), halfVector);
            specularPow = pow(saturate(NdotH), gMaterial.shininess);
            //鏡面反射
            specularSpotLight = gSpotLight.color.rgb * gSpotLight.intensity * specularPow * float32_t3(1.0f, 1.0f, 1.0f) * attenuationFactor * falloffFactor;
        }
        
        //最終的なカラー
        output.color.rgb = diffuseDirectionalLight + specularDirectionalLight + diffusePointLight + specularPointLight + diffuseSpotLight + specularSpotLight; //拡散反射+鏡面反射
        output.color.a = gMaterial.color.a * textureColor.a;
    }
    
    if (output.color.a <= 0.0f)
    {
        discard;
    }
    
    return output;
}