# NTX
`入口`

```cpp
NTX/src/NTX/Core/EntryPoint.h
Sandbox/src/SandboxApp.cpp
```

`主循环`
```cpp
void Application::Run();
void Application::DoFrame();
```
## Windows
### Window窗口类
这个类创建了一个Windows系统的程序窗口。Windows窗口提供了两个关键的自定义区域：数据存储区（GWLP_USERDATA）和消息处理函数存放区（GWLP_WNDPROC）。

`为什么需要多层回调函数？`

Windows API要求`lpfnWndProc`必须是静态函数指针，而不能是成员函数指针。但我们需要在消息处理中访问Window类的成员变量和方法，这就需要一个桥梁来连接静态回调函数和类成员函数。

`三层回调函数设计`

`第一层：HandleMsgSetup（初始化函数）`
```cpp
WC.lpfnWndProc = HandleMsgSetup;  // 窗口类注册时设置
```

`第二层：HandleMsgThunk（中转函数）`
```cpp
SetWindowLongPtr(hWnd, GWLP_WNDPROC, reinterpret_cast<LONG_PTR>(&Window::HandleMsgThunk));
```

`第三层：HandleMsg（真正的消息处理函数）`**`
```cpp
return pWnd->HandleMsg(hWnd, msg, wParam, lParam);
```

`完整实现流程`

```cpp 
// 1. 窗口类注册：设置初始回调函数
Window::WindowClass::WindowClass()
{
    WNDCLASSEX WC = {0};
    WC.lpfnWndProc = HandleMsgSetup;  // 必须是静态函数
    //...
}

// 2. 窗口创建：传递this指针
Window::Window(int width, int height, const wchar_t* name) : Width(width), Height(height)
{
    hWnd = CreateWindow(WindowClass::GetName(), name,
        WS_CAPTION|WS_MINIMIZEBOX|WS_SYSMENU, CW_USEDEFAULT, CW_USEDEFAULT,
        WR.right - WR.left, WR.bottom - WR.top, nullptr, nullptr,    
        WindowClass::GetInstance(), this);  // 传递Window实例的this指针
}

// 3. 初始化回调：只在WM_NCCREATE时执行一次
LRESULT Window::HandleMsgSetup(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam)
{
    if (msg == WM_NCCREATE)  // 窗口创建前的第一个消息
    {
        // 从lParam中提取CreateWindow传递的参数
        const CREATESTRUCTW* const pCreate = reinterpret_cast<CREATESTRUCTW*>(lParam);
        const Window* pWnd = static_cast<Window*>(pCreate->lpCreateParams);

        // 将Window实例指针存储到窗口的自定义数据区
        SetWindowLongPtr(hWnd, GWLP_USERDATA, reinterpret_cast<LONG_PTR>(pWnd));

        // 替换为真正的消息处理函数（中转函数）
        SetWindowLongPtr(hWnd, GWLP_WNDPROC, reinterpret_cast<LONG_PTR>(&Window::HandleMsgThunk));
        
        // 处理当前消息
        return pWnd->HandleMsg(hWnd, msg, wParam, lParam);
    }
    return DefWindowProcA(hWnd, msg, wParam, lParam);
}

// 4. 中转回调：恢复Window指针并调用成员函数
LRESULT Window::HandleMsgThunk(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam)
{
    // 从窗口数据区恢复Window实例指针
    const auto pWnd = reinterpret_cast<Window*>(GetWindowLongPtr(hWnd, GWLP_USERDATA));
    return pWnd->HandleMsg(hWnd, msg, wParam, lParam);
}

// 5. 真正的消息处理：可以访问所有Window成员
LRESULT Window::HandleMsg(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam)
{
    // 现在可以访问Window类的所有成员变量和方法
    // 处理具体消息...
}
```

`关键机制解析`

`1. CreateWindow的最后一个参数`
```cpp
hWnd = CreateWindow(....., this);  // 传递Window实例指针
```
这个参数会在`WM_NCCREATE`消息中通过`lParam`传递给回调函数。

`2. 参数传递链路`
```
CreateWindow的this参数 
→ CREATESTRUCT::lpCreateParams 
→ WM_NCCREATE的lParam 
→ Window实例指针 
→ GWLP_USERDATA存储
```

`3. 指针提取过程`
```cpp
// 从lParam获取CREATESTRUCT指针
const CREATESTRUCTW* const pCreate = reinterpret_cast<CREATESTRUCTW*>(lParam);

// 从CREATESTRUCT获取Window实例指针
const Window* pWnd = static_cast<Window*>(pCreate->lpCreateParams);
```

`总结`

1. **初始化阶段**：`HandleMsgSetup`只在`WM_NCCREATE`时执行一次，完成：
   - 从`lParam`中提取Window实例指针
   - 将指针存储到`GWLP_USERDATA`
   - 将消息处理函数替换为`HandleMsgThunk`

2. **运行阶段**：后续所有消息都直接由`HandleMsgThunk`处理：
   - 从`GWLP_USERDATA`恢复Window实例指针
   - 调用真正的成员函数`HandleMsg`

3. **消息处理**：`HandleMsg`作为成员函数，可以访问Window类的所有成员变量和方法。


还有一种更直接的方法，将Window类声明为全局变量，在`HandleMsgSetup`中直接使用`Window`。

例如:
```cpp
Window G_Window; //G_Window是全局变量.

Window::WindowClass::WindowClass()
{
    WNDCLASSEX WC = {0};
    WC.lpfnWndProc = HandleMsgSetup;  // 必须是静态函数
    //...
}

LRESULT HandleMsgSetup(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam)
{
    G_Window.HandleMsg(hWnd, msg, wParam, lParam);
}
```

## Gameplay
### UObject | AActor | Component | GameScene
鉴定为对UE的拙劣模仿.

UObject继承自Tickable类, Tickable类负责自动注册Tick函数到TickManager.

其实自动注册Tick函数的功能也可以直接写到UObject类中,但是我忘了为什么我没有这样写.

TickManager负责调用所有Tickable的Tick函数. 例如:UObject的Tick函数, 以及AActor的Tick函数.

在游戏主循环中每帧让TickManager调用所有Tickable的Tick函数. 并且这个Tick先于RenderTick调用.

```cpp
//精简省略后的代码
class TickManager
{
public:
    //...
    void Tick(float deltaTime);
    static TickManager& Get();

private:
    std::unordered_set<Tickable*> m_Tickables;
};


void TickManager::Tick(float deltaTime)
{
    for (auto tickable : m_Tickables)
    {
        if (tickable)
        {
            tickable->Tick(deltaTime);
        }
    }
}

void Application::Run()
{
    TickManager* TickManager = RuntimeGlobalContext::GetInstance().m_TickManager.get();
    while (true)
    {
       //....
        TickManager->Tick(DeletaTime);
        DoFrame();
    }
}
```

``Cast``


UObject头文件中还有一个Cast函数， 这个函数用来Cast Actor和Component. 

或者是 只要实现了_GetClassName和GetStaticClassName的类 都可以Cast.

写这个函数是因为不想用dynamic_cast<>(). 

Cast目前还只能判断A和B是不是同一个类, 不能判断A是不是B的子类.

```cpp
template<class To, class From>
inline To* Cast(From* ThisClass)
{
    static_assert(std::is_base_of<From, To>::value, "From must be base class of To.");
    if (ThisClass == nullptr)
    {
        return nullptr;
    }

    if (ThisClass->_GetClassName() == To::GetStaticClassName())
    {
        return static_cast<To*>(ThisClass);
    }
    return nullptr;
}
```

通过 ThisClass->_GetClassName() 和  To::GetStaticClassName() 是否相等来判断是否Cast成功.

如果使用:

```ThisClass::GetStaticClassName()  == To::GetStaticClassName()``` 

是不行的，因为GetStaticClassName是静态函数，而ThisClass是动态的，所以不能调用静态函数。

当ThisClass传进来的类型是AActor，但实际上可能是ACameraActor，

由于种种原因,例如 需要一个std::vector<AActor*> Actors来存储所有的AActor类， 于是在这个容器中 ACameraActor*的类型信息被擦除为AActor*，

Actors[1]其实存的是一个ACameraActor*，但是在遍历时
```cpp
class AActor
{
    virtual const char* _GetClassName() const {return "Actor"};
}

class ACameraActor : public AActor
{
    virtual const char* _GetClassName() const override {return "CameraActor"};
}

for(AActor* Actor : Actors)
{
    Cast<ACameraActor>(Actor);
}
```
在上面这个遍历中，vector中保存的所有东西都是AActor*类型，

到了Cast函数里面以后,ThisClass的类型是`AActor*`, 所以将调用到 AActor的_GetClassName

```cpp 
ThisClass::GetStaticClassName()  == To::GetStaticClassName()

AActor::GetStaticClassName()  == ACameraActor::GetStaticClassName() 
```
这样的Cast永远不会成功，因为ThisClass的类型永远都是AActor，获取不到真正的类型信息.

`正解`
```cpp
ThisClass->_GetClassName() == To::GetStaticClassName()
```
ThisClass使用指针，利用虚表调用到它自己override的_GetClassName函数，获取真正的类型信息.

继续这个例子:
```cpp
for(AActor* Actor : Actors)
{
    Cast<ACameraActor>(Actor);
}
```

如果遍历到的Actor恰好是ACameraActor类型， 那么将调用到ACameraActor的_GetClassName函数， 获取真正的类型信息.

模板特化后的Cast函数:
```cpp
class AActor
{
    virtual const char* _GetClassName() const {return "Actor"};
}

class ACameraActor : public AActor
{
    virtual const char* _GetClassName() const override {return "CameraActor"};
}

ACameraActor* Cast(AActor* ThisClass)
{
    static_assert(std::is_base_of<AActor, ACameraActor>::value, "From must be base class of To.");
    if (ThisClass == nullptr)
    {
        return nullptr;
    }

    if (ThisClass->_GetClassName() == ACameraActor::GetStaticClassName())
    {
        return static_cast<To*>(ThisClass);
    }
    return nullptr;
}
```

由于ThisClass是AActor*类型，指针利用虚表 查询到ACameraActor重写的_GetClassName函数， 获取到真正的类型信息.


`Actor & GameScene & ComponentBase`

把这3个放在一起是因为它们都有创建一个Actor或Component的能力. 正好用来说明初始化流程.


GameScene拥有SpawnActor的能力:
```cpp
template<class T, typename... Args>
T* GameScene::SpawnActor(Args&&... args)
{
	static_assert(std::is_base_of<AActor, T>::value, "T must be derived from Actor");

	auto actor = std::make_unique<T>(std::forward<Args>(args)...);
    actor->m_Scene = this;
	actor->BeginPlay();
	T* actorPtr = actor.get();
	m_Actors.push_back(std::move(actor));
	return actorPtr;
}
```
有时 Actor需要知道它所属的Scene 然后才能进行一些初始化, 所以在创造Actor时, 需要设置它的m_Scene指针.

并且不给Actor的构造函数添加额外的负担, 例如 创建一个新的Actor子类，必须要在构造函数添加一个GameScene参数,

我不想增加这种负担.
```cpp
class ACameraActor : public AActor
{
    ACameraActor(class GameScene* scene)
}
```

所以这就需要在SpawnActor中 创建actor后 再设置actor->m_Scene. 并且让Actor把一些初始化的流程放到BeginPlay中. 因为它在构造函数中还不知道m_Scene的存在.

或者使用 OnConstruct 来充当构造函数. 把构造函数中要做的事情 放到 OnConstruct 中.
```cpp
template<class T, typename... Args>
T* GameScene::SpawnActor(Args&&... args)
{
	static_assert(std::is_base_of<AActor, T>::value, "T must be derived from Actor");

	auto actor = std::make_unique<T>(std::forward<Args>(args)...);
    actor->m_Scene = this;
    actor->OnConstruct();
	actor->BeginPlay();
	T* actorPtr = actor.get();
	m_Actors.push_back(std::move(actor));
	return actorPtr;
}
```

`AddComponent`

在AActor添加Component时，直接在构造函数中将this传递进去. 

如果Component需要GameScene,它可以通过Owner来获取GameScene.

```cpp
class ComponentBase : public UObject
{
public:
    ComponentBase(AActor* Owner) :m_Owner(Owner) {}
}

template<typename T, typename... Args>
T* AActor::AddComponent(Args&&... args)
{
    static_assert(std::is_base_of<ComponentBase, T>::value, "T must be derived from ComponentBase");

    auto component = std::make_unique<T>(this,std::forward<Args>(args)...);
    component->BeginPlay();
    T* componentPtr = component.get();
    Components.push_back(std::move(component));

    return componentPtr;
}
```

`SceneComponent`

SceneComponent 这个组件作为RootComponent用来管理Transform. 

例如:要获取一个Actor的位置时， Actor实际上是在查询SceneComponent的Transform.

```cpp
AActor::AActor()
{
    std::unique_ptr<SceneComponent> SceneComp = std::make_unique<SceneComponent>(this);
    SetRootComponent(std::move(SceneComp));
}

void AActor::SetRootComponent(std::unique_ptr<SceneComponent> NewRootComponent)
{
    if (NewRootComponent == nullptr || NewRootComponent->GetOwner() != this) { return; }

    if (RootComponent == NewRootComponent) { return; }

    SceneComponent* OldRootComponent = RootComponent.get();

    RootComponent = std::move(NewRootComponent);

}

DirectX::XMFLOAT3 AActor::GetLocation() const
{
    return RootComponent->GetTranslationRef();
}

void AActor::SetLocation(DirectX::XMFLOAT3 Pos)
{
    RootComponent->SetTranslation(Pos);
}
```

DirectX的Math库，有时候需要XMFLOAT3& 来传递参数，例如:XMLoadFloat3

```XMVECTOR 是一种可移植类型，用于表示四个 32 位浮点或整数分量的矢量，每个分量都以最佳方式对齐并映射到硬件矢量寄存器。```

在矩阵运算中使用XMVECTOR 例如:XMMatrixLookAtLH

`XMMatrixLookAtLH:使用一个相机位置、一个向上的方向和一个焦点为左手坐标系构建一个视图矩阵.`

XMFLOAT3是普通的(x,y,z)3维向量. 一般使用XMFLOAT3.

因此添加了Ref函数.
```cpp
 XMVECTOR XMLoadFloat3(const XMFLOAT3* pSource) noexcept;

 const XMVECTOR camPosition = XMLoadFloat3(&GetLocationRef());

  // Actor
  DirectX::XMFLOAT3 GetLocation() const;
  DirectX::XMFLOAT3 GetRotation() const;
  DirectX::XMFLOAT3 GetScale() const;

  DirectX::XMFLOAT3& GetLocationRef() ;
  DirectX::XMFLOAT3& GetRotationRef() ;
  DirectX::XMFLOAT3& GetScaleRef() ;

  // SceneComponent
  DirectX::XMFLOAT3 GetTranslation()	const	{ return Translation; }
  DirectX::XMFLOAT3 GetRotation()		const	{ return Rotation; }
  DirectX::XMFLOAT3 GetScale()		    const	{ return Scale; }
  
  DirectX::XMFLOAT3& GetTranslationRef()		{ return Translation; }
  DirectX::XMFLOAT3& GetRotationRef()			{ return Rotation; }
  DirectX::XMFLOAT3& GetScaleRef()			    { return Scale; }
```


### Delegate

```cpp
#define DECLARE_DELEGATE(DelegateName) using DelegateName = TDelegate<>;
#define DECLARE_DELEGATE_OneParam(DelegateName, Param1) using DelegateName = TDelegate<Param1>;
```

这个类主要是一个便餐模板,通过变参来实现可以绑定N个参数的函数.

如果我要实现可以绑定和移除一个Actor的函数，我需要保存这个Actor的指针 以及 这个函数的指针.

Actor指针用来和函数做一个绑定, 要注册时 把Actor的指针和函数的指针 作为一组数据保存起来.并返回一个ID.

要解绑时,通过Actor的指针来查找到对应的所有函数指针 然后移除.  或者 通过ID来移除单个函数.


## Editor UI

### ImguiManager
Application类中添加了一个ImguiManager的成员...

```cpp
class Application
{
    std::unique_ptr<ImguiManager> m_ImGuiManager;
}

Application::Application()
{
    m_ImGuiManager = std::make_unique<ImguiManager>();
    //...
    m_Window = std::make_unique<Window>(static_cast<int>(Width), static_cast<int>(Height), L"NTX");
    //...
    m_ImGuiManager->SetGameScene(m_Scene.get());
    m_ImGuiManager->bReadyRender = true;
}
```
ImGuiManager先于Window创建, 因为Window::HandleMsg需要调用ImGui的函数，所以ImGuiManager要先于Window创建.
```cpp
LRESULT Window::HandleMsg(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam)
{
    if (ImGui_ImplWin32_WndProcHandler(hWnd, msg, wParam, lParam))
    {
        return true;
    }
    const auto& imio = ImGui::GetIO();
    //...
}
```

ImGuiManager的构造函数中初始化了ImGui的Context和IO,析构时自动释放ImGui相关内容，不需要额外负担.
```cpp
ImguiManager::ImguiManager(float width, float height)
    : Width(width), Height(height)
{
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();

    ImGuiIO& io = ImGui::GetIO();
    io.ConfigFlags |= ImGuiConfigFlags_DockingEnable;

    float FrontSize = 16.0f;
    ImFont* font = io.Fonts->AddFontFromFileTTF("assets/font/JetBrainsMono-Regular.ttf", FrontSize);

    ImGui::StyleColorsDark();
    auto& style = ImGui::GetStyle();
    style.WindowMinSize.x = 350.f;
    SetDarkThemeColors();
}

ImguiManager::~ImguiManager()
{
    ImGui_ImplDX11_Shutdown();
    ImGui_ImplWin32_Shutdown();
    ImGui::DestroyContext();
}
```
Editor UI绘制:

`void ImguiManager::DrawEditorUI()`

```cpp
void ImguiManager::OnImGuiRender()
{
    if (bReadyRender == false)
    {
        return;
    }
    if (m_Graphics == nullptr)
    {
        m_Graphics = RuntimeGlobalContext::GetInstance().m_Gfx;
        return;
    }
    DockSpace();
    // 场景细节面板
    m_SceneHierarchyPanel.OnImGuiRender();

    // 内容浏览器面板
    m_ContentBrowerPanel.OnImGuiRender();

    // 主要是场景窗口,通过获取DX11渲染的贴图来实现
    DrawEditorUI();
}
```

调用堆栈:

```cpp
>	Sandbox.exe!ImguiManager::DrawEditorUI()
 	Sandbox.exe!ImguiManager::OnImGuiRender()
 	Sandbox.exe!Application::DoFrame()
 	Sandbox.exe!Application::Run()
 	Sandbox.exe!main()
```
#### 细节面板

世界场景Actor列表: 遍历场景中的Actor: m_Context->m_Actors 实现...

属性面板:通过不断获取m_SelectionContext来判断是否选中了某个Actor. 如果选中了某个Actor，那么在属性面板显示这个Actor的所有组件属性

```cpp
void SceneHierarchyPanel::OnImGuiRender()
{
    ImGui::Begin("Scene Hierarchy");

    if (m_Context)
    {
        for (const auto& actor : m_Context->m_Actors)
        {
            DrawEntityNode(actor.get());
        }
    }

    // 点击空白处取消选择
    if (ImGui::IsMouseDown(0) && ImGui::IsWindowHovered())
    {
        m_SelectionContext = nullptr;
    }
    ImGui::End();


    ImGui::Begin("Properties");
    if (m_SelectionContext)
    {
        DrawComponents(m_SelectionContext);
    }

    ImGui::End();
}
```

自定义的细节面板

实际上是在DetailCustomManager中注册相关组件的绘制方式. 封装成函数 保存在DetailCustomManager里面.

选中Actor时，通过组件名字去DetailCustomManager里面查找对应的函数 绘制细节面板的内容.
```cpp
void SceneHierarchyPanel::DrawComponents(AActor* actor)
{
    //...
     ComponentBase* RootComp = actor->GetRootComponent();
    if (RootComp)
    {
        auto Func = DetailCustomManager::Get().FindRegisterByClassName(RootComp->_GetClassName());
        if (ImGui::TreeNodeEx(RootComp->_GetClassName(), treeNodeFlags))
        {
            if (Func)
            {
                Func(RootComp);
                ImGui::Spacing();
            }
            ImGui::TreePop();
        }
    }

    auto components = actor->GetAllComponents();
    if (!components.empty())
    {
        for (auto* component : components)
        {
            if (component)
            {
                auto Func = 
                DetailCustomManager::Get().FindRegisterByClassName(component->_GetClassName());

                if (ImGui::TreeNodeEx(component->_GetClassName(), treeNodeFlags))
                {
                    if (Func)
                    {
                        Func(component);
                        ImGui::Spacing();
                    }
                    ImGui::TreePop();
                }
            }
        }
    }
}
```


例如:StaticMeshComponent 的细节面板注册:

1.创建StaticMeshCompDetailCustom类

```cpp
class StaticMeshComponent : public ComponentBase
{
//....
public:
	static const char* GetStaticClassName()		{ return "StaticMeshComponent"; }
}

//继承自IDetailCustomization 只是因为DetailCustomManager保存的是IDetailCustomization的指针.
class StaticMeshCompDetailCustom : public IDetailCustomization
{
public:
	StaticMeshCompDetailCustom();
    
    // 这个函数用来告诉细节面板如何绘制界面
	virtual void Register(ComponentBase* component) override;
    
    // 必须返回组件名称，细节面板通过这个名称来匹配Register函数
	virtual std::string _GetClassName() override;
};

void StaticMeshCompDetailCustom::Register(ComponentBase* component)
{
    StaticMeshComponent* staticMeshComp = static_cast<StaticMeshComponent*>(component);
    if (staticMeshComp)
    {
        std::string modelPath = staticMeshComp->GetModelPath();

        ImGui::Text("Mesh:%s", modelPath.c_str());
    }
}

std::string StaticMeshCompDetailCustom::_GetClassName()
{
	return StaticMeshComponent::GetStaticClassName();
}
```

2.在Mnager中注册:

Manager将ClassName和RegisterFunc保存起来. 细节面板要绘制StaticMeshComponent的属性时，就来Manager中查找对应的RegisterFunc执行.

```cpp
void DetailCustomManager::Init()
{
	m_DetailCustomList.push_back(std::make_unique<StaticMeshCompDetailCustom>());

	RegisterList();
}

void DetailCustomManager::RegisterList()
{
	for (auto& Reg : m_DetailCustomList)
	{
		Register(Reg->_GetClassName(), [this, regPtr = Reg.get()](ComponentBase* component)
		{
			regPtr->Register(component);
		});
	}
}
```
注册调用堆栈:
```cpp
>	Sandbox.exe!DetailCustomManager::RegisterList()
 	Sandbox.exe!DetailCustomManager::Init()
 	Sandbox.exe!RuntimeGlobalContext::StartSystems()
 	Sandbox.exe!Application::Application()
```
