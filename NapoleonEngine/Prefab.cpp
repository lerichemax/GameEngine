#include "PCH.h"
#include "Prefab.h"

Prefab::Prefab(std::string const& name)
	:BaseScene(name),
	m_pRootEntity{ NULL_ENTITY }
{
}

std::shared_ptr<GameObject> Prefab::CreateGameObject()
{
	auto newobject = BaseScene::CreateGameObject();

	if (m_pRootEntity == NULL_ENTITY)
	{
		m_pRootEntity = newobject->GetEntity();
	}
	else
	{
		m_pRegistry->AddChild(m_pRootEntity, newobject->GetEntity());
	}

	return newobject;
}

void Prefab::Serialize(StreamWriter& writer) const
{
	writer.WriteString("name", m_Name);

	m_pRegistry->SerializeEntities(writer);
}