#include "ntxpch.h"
#include "SceneSerializer.h"
#include "yaml-cpp/yaml.h"
#include "Core/GameFramework/GameScene.h"
#include <fstream>
#include "Core/GameFramework/Actor.h"
#include "Core/GameFramework/Component/StaticMeshComponent.h"
#include "Core/GameFramework/Component/BillboardComponent.h"
#include "Core/GameFramework/Component/PointLightComponent.h"
#include <DirectXMath.h>
#include "Core/Utilities/FunctionLibrary/FunctionLibrary.h"

YAML::Emitter& operator<<(YAML::Emitter& out, const DirectX::XMFLOAT3& v)
{
	out << YAML::Flow;
	out << YAML::BeginSeq << v.x << v.y << v.z << YAML::EndSeq;
	return out;
}


SceneSerializer::SceneSerializer(GameScene* scene)
	: m_Scene(scene)
{}

static void SerializeObject(YAML::Emitter& out,AActor* actor)
{
	out << YAML::BeginMap;
	out << YAML::Key << "Actor" << YAML::Value << "31415926";

	out << YAML::Key << "Root";
	out << YAML::BeginMap;
	std::string Name = actor->GetName();
	DirectX::XMFLOAT3 Position = actor->GetLocation();
	DirectX::XMFLOAT3 Rotation = actor->GetRotation();
	DirectX::XMFLOAT3 Scale = actor->GetScale();

	out << YAML::Key << "Name" << YAML::Value << Name;
	out << YAML::Key << "Position" << YAML::Value << Position;
	out << YAML::Key << "Rotation" << YAML::Value << Rotation;
	out << YAML::Key << "Scale" << YAML::Value << Scale;
	out << YAML::EndMap;

	
	if (StaticMeshComponent* StaticMeshComp = actor->GetComponent<StaticMeshComponent>())
	{
		out << YAML::Key << "StaticMeshComp";
		out << YAML::BeginMap;
		auto MeshPath = StaticMeshComp->GetModelPath();
		auto TexPath = StaticMeshComp->GetTexPath();
		auto VSPath = StaticMeshComp->GetVSPath();
		auto PSPath = StaticMeshComp->GetPSPath();


		out << YAML::Key << "ModelPath" << YAML::Value << MeshPath;
		out << YAML::Key << "TexPath" << YAML::Value << TexPath;
		out << YAML::Key << "VSPath" << YAML::Value << VSPath;
		out << YAML::Key << "PSPath" << YAML::Value << PSPath;

		out << YAML::EndMap;
	}

	if (BillboardComponent* BillboardComp = actor->GetComponent<BillboardComponent>())
	{
		out << YAML::Key << "BillboardComp";
		out << YAML::BeginMap;
		out << YAML::EndMap;
	}

	if (PointLightComponent* PointLightComp = actor->GetComponent<PointLightComponent>())
	{
		out << YAML::Key << "PointLightComp";
		out << YAML::BeginMap;
		out << YAML::EndMap;
	}
	out << YAML::EndMap;
}

void SceneSerializer::Serialize(const std::string& filePath)
{
	YAML::Emitter out;
	out << YAML::BeginMap;
	out << YAML::Key << "Scene" << YAML::Value << "Untitled";
	out << YAML::Key << "Actors"  << YAML::Value << YAML::BeginSeq;

	for (auto& actor : m_Scene->m_Actors)
	{
		if (actor->ShouldSerialize())
		{
			SerializeObject(out,actor.get());
		}
	}

	out << YAML::EndSeq;
	out << YAML::EndMap;

	std::ofstream fout(filePath);
	fout << out.c_str();
}

void SceneSerializer::SerializeRuntime(const std::string& filePath)
{

}

bool SceneSerializer::DeSerialize(const std::string& filePath)
{
	m_Scene->DestroyScene();
	std::ifstream stream(filePath);
	std::stringstream strStream;
	strStream << stream.rdbuf();

	YAML::Node data = YAML::Load(strStream.str());
	if(!data["Scene"])
	{
		return false;
	}

	std::string sceneName = data["Scene"].as<std::string>();

	YAML::Node Actors = data["Actors"];
	if (Actors)
	{
		for (auto actor : Actors)
		{
			uint64_t uuid = actor["Actor"].as<uint64_t>();

			//----------Actor Self----------//
			YAML::Node root = actor["Root"];
			if (!root)
			{
				continue;
			}

			std::string name = root["Name"].as<std::string>();
			DirectX::XMFLOAT3 position{};
			DirectX::XMFLOAT3 rotation{};
			DirectX::XMFLOAT3 scale{};

			YAML::Node positionNode = root["Position"];
			YAML::Node rotationNode = root["Rotation"];
			YAML::Node scaleNode = root["Scale"];
			position = DirectX::XMFLOAT3(positionNode[0].as<float>(), positionNode[1].as<float>(), positionNode[2].as<float>());
			rotation = DirectX::XMFLOAT3(rotationNode[0].as<float>(), rotationNode[1].as<float>(), rotationNode[2].as<float>());
			scale = DirectX::XMFLOAT3(scaleNode[0].as<float>(), scaleNode[1].as<float>(), scaleNode[2].as<float>());


			AActor* SpawnedActor = m_Scene->SpawnActor<AActor>();
			SpawnedActor->Name = name;
			SpawnedActor->SetLocation(position);
			SpawnedActor->SetRotation(rotation);
			SpawnedActor->SetScale(scale);

			//----------Component----------//
			YAML::Node StaticMeshNode = actor["StaticMeshComp"];
			if (StaticMeshNode)
			{
				std::string MeshPath = StaticMeshNode["ModelPath"].as<std::string>();
				std::string VSPath = StaticMeshNode["VSPath"].as<std::string>();
				std::string PSPath = StaticMeshNode["PSPath"].as<std::string>();
				std::string TexPath = StaticMeshNode["TexPath"].as<std::string>();

				StaticMeshComponent* StaticMeshComp = SpawnedActor->AddComponent<StaticMeshComponent>(MeshPath,TexPath,VSPath,PSPath);
			
			}

			YAML::Node BillboardNode = actor["BillboardComp"];
			if (BillboardNode)
			{
				BillboardComponent* BillboardComp = SpawnedActor->AddComponent<BillboardComponent>();
			}

			YAML::Node PointLightNode= actor["PointLightComp"];
			if (PointLightNode)
			{
				PointLightComponent* PointLightComp = SpawnedActor->AddComponent<PointLightComponent>();
			}
		}
	}

	return true;
}

bool SceneSerializer::DeSerializeRuntime(const std::string& filePath)
{
	return false;
}
