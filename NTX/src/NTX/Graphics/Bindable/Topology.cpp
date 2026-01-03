#include "ntxpch.h"
#include "Topology.h"
#include "BindableCodex.h"

Topology::Topology(D3D11_PRIMITIVE_TOPOLOGY type) : Type(type)
{
}

void Topology::Bind()
{
    auto Context = GetContext();
    Context->IASetPrimitiveTopology(Type);
}

std::shared_ptr<Topology> Topology::Resolve( D3D11_PRIMITIVE_TOPOLOGY type)
{
	return Codex::Resolve<Topology>(type);
}

std::string Topology::GenerateUID(D3D11_PRIMITIVE_TOPOLOGY type)
{
	using namespace std::string_literals;
	return typeid(Topology).name() + "#"s + std::to_string(type);
}

std::string Topology::GetUID() const noexcept
{
	return GenerateUID(Type);
}