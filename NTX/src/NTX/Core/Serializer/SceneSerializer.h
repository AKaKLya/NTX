#pragma once

class GameScene;
class SceneSerializer
{
public:
	SceneSerializer(GameScene* scene);

	void Serialize(const std::string& filePath);
	void SerializeRuntime(const std::string& filePath);

	bool DeSerialize(const std::string& filePath);
	bool DeSerializeRuntime(const std::string& filePath);
private:
	GameScene* m_Scene;
};

