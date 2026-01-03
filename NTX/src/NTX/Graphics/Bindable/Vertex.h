#pragma once
#include <vector>
#include <type_traits>
#include "Graphics/Graphics.h"


/*
	VertexLayout layout;
	layout.Append(VertexLayout::Position3D).Append(VertexLayout::Texture2D);
	VertexBuffer vb(std::move(layout));

	|----------------------------------------------------------------------|
	|VertexBuffer::buffer: []  (空vector, 0字节)							   |
	|VertexBuffer::layout:												   |
	|elements[0]: Element(Position3D, 0)  // 偏移0						   |
	|elements[1]: Element(Texture2D, 12)  // 偏移12 (sizeof(XMFLOAT3))	   |
	|----------------------------------------------------------------------|

	第一次调用 EmplaceBack
	vb.EmplaceBack(
	DirectX::XMFLOAT3(1.0f, 2.0f, 3.0f),  // Position3D
	DirectX::XMFLOAT2(0.5f, 0.5f)         // Texture2D  );

	1: buffer.resize()
	原大小: 0字节
	新大小: 0 + 20字节 (12+8)
	分配20字节的连续内存

	|-------------------------------------------------------------------------|
	|Before: []																  |
	|After:  [ 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 ]  |
	|		↑                               ↑								  |
	|		0                               20字节 (未初始化)					  |
	|-------------------------------------------------------------------------|

	2: Back() 创建 Vertex 视图
	Vertex back(buffer.data() + buffer.size() - layout.Size(), layout);
	// buffer.data() + 20 - 20 = buffer.data() + 0
	// Vertex的pData指向buffer起始位置

	3: SetAttributeByIndex(0, pos, tex)
	设置第一个属性 (Position3D)
	// element[0] 类型: Position3D, 偏移: 0
	// 写入 XMFLOAT3(1.0f, 2.0f, 3.0f)
	|-------------------------------------------------------------------------|
	|[ 00 00 80 3F 00 00 00 40 00 00 40 40 ?? ?? ?? ?? ?? ?? ?? ?? ]		  |
	|  ↑         ↑         ↑         ↑										  |
	|  1.0f      2.0f      3.0f      Texture2D区域(未设置)					  |
	|-------------------------------------------------------------------------|

	设置第二个属性 (Texture2D)
	// element[1] 类型: Texture2D, 偏移: 12
	// 写入 XMFLOAT2(0.5f, 0.5f)
	|-------------------------------------------------------------------------|
	| 00 00 80 3F 00 00 00 40 00 00 40 40 00 00 00 3F 00 00 00 3F ]			  |
	|  ↑         ↑         ↑         ↑         ↑         ↑					  |
	|  1.0f      2.0f      3.0f      0.5f      0.5f      填充结束				  |
	|  0-3       4-7       8-11      12-15     16-19						  |
	|-------------------------------------------------------------------------|


	第二次调用 EmplaceBack
	vb.EmplaceBack(
	DirectX::XMFLOAT3(4.0f, 5.0f, 6.0f),
	DirectX::XMFLOAT2(1.0f, 1.0f));

	步骤1: buffer.resize(20 + 20 = 40字节)
	|------------------------------------------------------------------------------|
	|Before: [1.0 2.0 3.0 0.5 0.5] (20字节)										   |
	|After:  [1.0 2.0 3.0 0.5 0.5 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00] |
	|		↑                    ↑                                              ↑  |
	|		0                    20                                             40 |
	|		顶点0                顶点1起始位置(未初始化)							   |
	|------------------------------------------------------------------------------|

	顶点0: [1.0 2.0 3.0 0.5 0.5]     // 偏移0-19
	顶点1: [4.0 5.0 6.0 1.0 1.0]     // 偏移20-39

	|------------------------------------------------------------------------------|
	|地址:   0-3    4-7    8-11   12-15  16-19  20-23  24-27  28-31  32-35  36-39   |
	|数据:   1.0f   2.0f   3.0f   0.5f   0.5f   4.0f   5.0f   6.0f   1.0f   1.0f	   |
	|类型:   Pos3D         Tex2D         Pos3D         Tex2D						   |
	|------------------------------------------------------------------------------|

	[数据访问过程]
	读取顶点1的位置数据
	Vertex v = vb[1];  // pData = buffer.data() + 20
	auto& pos = v.Attr<VertexLayout::Position3D>();

	内存访问：
	Vertex::pData → buffer[20]
	查找Position3D偏移: 0
	实际访问: buffer[20 + 0] = buffer[20] → 读取4.0f, 5.0f, 6.0f

	修改顶点0的纹理坐标
	vb[0].Attr<VertexLayout::Texture2D>() = XMFLOAT2(0.8f, 0.2f);
	内存修改：
	Vertex::pData → buffer[0]
	查找Texture2D偏移: 12
	实际写入: buffer[0 + 12] = buffer[12] → 写入0.8f, 0.2f

	修改后内存：
	顶点0: [1.0 2.0 3.0 0.8 0.2]  // 纹理坐标已更新
	顶点1: [4.0 5.0 6.0 1.0 1.0]


=================================================================
// 1. 定义顶点布局
Dvtx::VertexLayout layout;
layout.Append(Dvtx::VertexLayout::Position3D);  // 3D位置
layout.Append(Dvtx::VertexLayout::Float4Color);  // RGBA颜色

// 2. 创建顶点缓冲区
Dvtx::VertexBuffer vertexBuffer(layout);

// 3. 添加顶点数据
vertexBuffer.EmplaceBack(
	DirectX::XMFLOAT3(0.0f, 0.5f, 0.0f),    // 位置
	DirectX::XMFLOAT4(1.0f, 0.0f, 0.0f, 1.0f) // 颜色(红色)
);

vertexBuffer.EmplaceBack(
	DirectX::XMFLOAT3(0.5f, -0.5f, 0.0f),
	DirectX::XMFLOAT4(0.0f, 1.0f, 0.0f, 1.0f) // 绿色
);

// 4. 访问和修改顶点数据
auto vertex = vertexBuffer[0];
auto& position = vertex.Attr<Dvtx::VertexLayout::Position3D>();
position.x = 1.0f;  // 修改X坐标

// 5. 获取D3D输入布局描述
auto d3dLayout = layout.GetD3DLayout();
// 可用于创建D3D输入布局

--------------------------------------------------------------------------
// 定义包含多种数据的顶点布局
Dvtx::VertexLayout complexLayout;
complexLayout.Append(Dvtx::VertexLayout::Position3D);  // 位置
complexLayout.Append(Dvtx::VertexLayout::Normal);     // 法线
complexLayout.Append(Dvtx::VertexLayout::Texture2D);   // UV坐标
complexLayout.Append(Dvtx::VertexLayout::BGRAColor);   // 顶点色

Dvtx::VertexBuffer complexBuffer(complexLayout);

// 添加顶点
complexBuffer.EmplaceBack(
	DirectX::XMFLOAT3(0.0f, 1.0f, 0.0f),     // 位置
	DirectX::XMFLOAT3(0.0f, 0.0f, 1.0f),     // 法线
	DirectX::XMFLOAT2(0.5f, 1.0f),           // UV坐标
	Dvtx::BGRAColor{255, 255, 255, 255}   // 颜色(白色)
);


*/



namespace Dvtx
{
	struct BGRAColor
	{
		unsigned char a;
		unsigned char r;
		unsigned char g;
		unsigned char b;
	};

	class VertexLayout
	{
	public:
		enum ElementType
		{
			Position2D,
			Position3D,
			Texture2D,
			Normal,
			Float3Color,
			Float4Color,
			BGRAColor,
			Count,
		};
		template<ElementType> struct Map;
		template<> struct Map<Position2D>
		{
			using SysType = DirectX::XMFLOAT2;
			static constexpr DXGI_FORMAT dxgiFormat = DXGI_FORMAT_R32G32_FLOAT;
			static constexpr const char* semantic = "Position";
			static constexpr const char* code = "P2";
		};
		template<> struct Map<Position3D>
		{
			using SysType = DirectX::XMFLOAT3;
			static constexpr DXGI_FORMAT dxgiFormat = DXGI_FORMAT_R32G32B32_FLOAT;
			static constexpr const char* semantic = "Position";
			static constexpr const char* code = "P3";
		};
		template<> struct Map<Texture2D>
		{
			using SysType = DirectX::XMFLOAT2;
			static constexpr DXGI_FORMAT dxgiFormat = DXGI_FORMAT_R32G32_FLOAT;
			static constexpr const char* semantic = "Texcoord";
			static constexpr const char* code = "T2";
		};
		template<> struct Map<Normal>
		{
			using SysType = DirectX::XMFLOAT3;
			static constexpr DXGI_FORMAT dxgiFormat = DXGI_FORMAT_R32G32B32_FLOAT;
			static constexpr const char* semantic = "Normal";
			static constexpr const char* code = "N";
		};
		template<> struct Map<Float3Color>
		{
			using SysType = DirectX::XMFLOAT3;
			static constexpr DXGI_FORMAT dxgiFormat = DXGI_FORMAT_R32G32B32_FLOAT;
			static constexpr const char* semantic = "Color";
			static constexpr const char* code = "C3";
		};
		template<> struct Map<Float4Color>
		{
			using SysType = DirectX::XMFLOAT4;
			static constexpr DXGI_FORMAT dxgiFormat = DXGI_FORMAT_R32G32B32A32_FLOAT;
			static constexpr const char* semantic = "Color";
			static constexpr const char* code = "C4";
		};
		template<> struct Map<BGRAColor>
		{
			using SysType = Dvtx::BGRAColor;
			static constexpr DXGI_FORMAT dxgiFormat = DXGI_FORMAT_R8G8B8A8_UNORM;
			static constexpr const char* semantic = "Color";
			static constexpr const char* code = "C8";
		};

		class Element
		{
		public:
			Element(ElementType type, size_t offset);
			size_t GetOffsetAfter() const ;
			size_t GetOffset() const;
			size_t Size() const ;
			static constexpr size_t SizeOf(ElementType type) ;
			ElementType GetType() const noexcept;
			D3D11_INPUT_ELEMENT_DESC GetDesc() const ;
			const char* GetCode() const noexcept;
		private:
			template<ElementType type>
			static constexpr D3D11_INPUT_ELEMENT_DESC GenerateDesc(size_t offset) noexcept
			{
				return { Map<type>::semantic,0,Map<type>::dxgiFormat,0,(UINT)offset,D3D11_INPUT_PER_VERTEX_DATA,0 };
			}
		private:
			ElementType type;
			size_t offset;
		};
	public:
		template<ElementType Type>
		const Element& Resolve() const 
		{
			for (auto& e : elements)
			{
				if (e.GetType() == Type)
				{
					return e;
				}
			}
			assert("Could not resolve element type" && false);
			return elements.front();
		}
		const Element& ResolveByIndex(size_t i) const ;
		VertexLayout& Append(ElementType type) ;
		size_t Size() const ;
		size_t GetElementCount() const noexcept;
		std::vector<D3D11_INPUT_ELEMENT_DESC> GetD3DLayout() const ;
		std::string GetCode() const ;
	private:
		std::vector<Element> elements;
	};

	class Vertex
	{
		friend class VertexBuffer;
	public:
		template<VertexLayout::ElementType Type>
		auto& Attr() 
		{
			auto pAttribute = pData + layout.Resolve<Type>().GetOffset();
			return *reinterpret_cast<typename VertexLayout::Map<Type>::SysType*>(pAttribute);
		}
		template<typename T>
		void SetAttributeByIndex(size_t i, T&& val) 
		{
			const auto& element = layout.ResolveByIndex(i);
			auto pAttribute = pData + element.GetOffset();
			switch (element.GetType())
			{
				case VertexLayout::Position2D:
					SetAttribute<VertexLayout::Position2D>(pAttribute, std::forward<T>(val));
					break;
				case VertexLayout::Position3D:
					SetAttribute<VertexLayout::Position3D>(pAttribute, std::forward<T>(val));
					break;
				case VertexLayout::Texture2D:
					SetAttribute<VertexLayout::Texture2D>(pAttribute, std::forward<T>(val));
					break;
				case VertexLayout::Normal:
					SetAttribute<VertexLayout::Normal>(pAttribute, std::forward<T>(val));
					break;
				case VertexLayout::Float3Color:
					SetAttribute<VertexLayout::Float3Color>(pAttribute, std::forward<T>(val));
					break;
				case VertexLayout::Float4Color:
					SetAttribute<VertexLayout::Float4Color>(pAttribute, std::forward<T>(val));
					break;
				case VertexLayout::BGRAColor:
					SetAttribute<VertexLayout::BGRAColor>(pAttribute, std::forward<T>(val));
					break;
				default:
					assert("Bad element type" && false);
			}
		}
	protected:
		Vertex(char* pData, const VertexLayout& layout) ;
	private:
		// enables parameter pack setting of multiple parameters by element index
		template<typename First, typename ...Rest>
		void SetAttributeByIndex(size_t i, First&& first, Rest&&... rest) 
		{
			SetAttributeByIndex(i, std::forward<First>(first));
			SetAttributeByIndex(i + 1, std::forward<Rest>(rest)...);
		}
		// helper to reduce code duplication in SetAttributeByIndex
		template<VertexLayout::ElementType DestLayoutType, typename SrcType>
		void SetAttribute(char* pAttribute, SrcType&& val) 
		{
			using Dest = typename VertexLayout::Map<DestLayoutType>::SysType;
			if constexpr (std::is_assignable<Dest, SrcType>::value)
			{
				*reinterpret_cast<Dest*>(pAttribute) = val;
			}
			else
			{
				assert("Parameter attribute type mismatch" && false);
			}
		}
	private:
		char* pData = nullptr;
		const VertexLayout& layout;
	};

	class ConstVertex
	{
	public:
		ConstVertex(const Vertex& v) ;
		template<VertexLayout::ElementType Type>
		const auto& Attr() const 
		{
			return const_cast<Vertex&>(vertex).Attr<Type>();
		}
	private:
		Vertex vertex;
	};

	class VertexBuffer
	{
	public:
		VertexBuffer(VertexLayout layout) ;
		const char* GetData() const ;
		const VertexLayout& GetLayout() const noexcept;
		size_t Size() const ;
		size_t SizeBytes() const ;
		template<typename ...Params>
		void EmplaceBack(Params&&... params) 
		{
			assert(sizeof...(params) == layout.GetElementCount() && "Param count doesn't match number of vertex elements");
			buffer.resize(buffer.size() + layout.Size());
			Back().SetAttributeByIndex(0u, std::forward<Params>(params)...);
		}
		Vertex Back() ;
		Vertex Front() ;
		Vertex operator[](size_t i) ;
		ConstVertex Back() const ;
		ConstVertex Front() const ;
		ConstVertex operator[](size_t i) const ;
	private:
		std::vector<char> buffer;
		VertexLayout layout;
	};
}