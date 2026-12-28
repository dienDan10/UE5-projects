# Unreal Engine Subsystems – Hướng dẫn tổng hợp

> Tài liệu tổng hợp các nội dung đã thảo luận về Subsystem trong Unreal Engine 5, tập trung vào lifetime, phạm vi quản lý, cách khai báo/khởi tạo, cách truy cập và cách lựa chọn loại phù hợp khi thiết kế game như **BattleBlaster**.

---

## 1. Subsystem là gì?

Subsystem là một cơ chế của Unreal Engine giúp tổ chức các service hoặc manager theo một **vòng đời (lifetime) xác định**.

Thay vì tự tạo một `UObject` manager, giữ con trỏ, tự quyết định lúc nào khởi tạo và lúc nào hủy, ta có thể tạo một class kế thừa từ loại Subsystem phù hợp. Unreal sẽ quản lý instance đó theo owner tương ứng.

Ví dụ:

- Service cần tồn tại xuyên suốt một phiên chơi: `UGameInstanceSubsystem`.
- Manager chỉ có ý nghĩa trong một World: `UWorldSubsystem`.
- Service riêng cho từng local player: `ULocalPlayerSubsystem`.
- Service cấp engine: `UEngineSubsystem`.

### Subsystem có phải Actor không?

Không. Subsystem là các class kế thừa từ `USubsystem` và `UObject`, không phải `AActor`.

Vì vậy, thông thường Subsystem:

- Không có Transform, Location, Rotation hoặc Scale.
- Không cần đặt vào Level.
- Không cần gọi `SpawnActor()` để tạo instance.
- Không có collision như Actor.
- Được Unreal tạo và quản lý theo lifecycle của subsystem collection tương ứng.

Subsystem phù hợp với logic/service quản lý. Nếu đối tượng cần hiện diện trong World, có Transform, collision, replication hoặc tương tác như một thực thể gameplay, `AActor` có thể phù hợp hơn.

---

## 2. Các loại Subsystem cần biết

Có bốn loại runtime subsystem chính thường gặp:

| Loại | Owner / phạm vi | Lifetime khái quát | Ví dụ |
|---|---|---|---|
| `UEngineSubsystem` | Engine | Theo Engine instance | Service cấp engine |
| `UGameInstanceSubsystem` | Game Instance | Theo Game Instance | Save service, session service |
| `UWorldSubsystem` | World | Theo World | Spawn manager, object pool của World |
| `ULocalPlayerSubsystem` | Local Player | Theo Local Player | Input/UI service riêng của người chơi |

Ngoài ra còn có `UEditorSubsystem`, dành cho công cụ và workflow trong Unreal Editor, không phải subsystem gameplay runtime thông thường.

### 2.1. `UEngineSubsystem`

- Được quản lý bởi `UEngine`.
- Có phạm vi rộng ở cấp engine.
- Thích hợp với chức năng thực sự cần tồn tại ở cấp engine, không gắn riêng với một game session hay một World.

Ví dụ khái niệm: một service dùng chung cho nhiều game instance trong cùng engine process.

Trong gameplay thông thường, bạn hiếm khi cần tự tạo loại này.

### 2.2. `UGameInstanceSubsystem`

- Được quản lý bởi `UGameInstance`.
- Tồn tại cùng Game Instance.
- Thường sống qua các lần chuyển map thông thường trong cùng Game Instance.
- Phù hợp với service không nên bị tạo lại mỗi khi đổi map.

Ví dụ:

- Save/load manager.
- Session manager.
- Game-wide configuration service.
- Service lưu dữ liệu runtime cần dùng qua nhiều map.

Lưu ý: `UGameInstanceSubsystem` không tự động đồng nghĩa với dữ liệu được lưu vĩnh viễn sau khi thoát game. Khi Game Instance bị hủy, subsystem cũng kết thúc lifetime. Muốn lưu lâu dài cần cơ chế save/persistence riêng.

### 2.3. `UWorldSubsystem`

- Được quản lý bởi một `UWorld`.
- Tồn tại theo lifetime của World đó.
- Khi World bị teardown, subsystem tương ứng cũng được deinitialize.
- Một process có thể có nhiều World, chẳng hạn trong Editor hoặc PIE; không nên giả định toàn bộ game chỉ có đúng một World.

Ví dụ:

- Object pool dành riêng cho World.
- Spawn manager.
- World-specific interaction service.
- Quản lý các đối tượng hoặc dữ liệu chỉ có ý nghĩa trong World hiện tại.

**Phân biệt World và Level:** `UWorld` không đồng nghĩa với một `ULevel`. Một World có thể chứa persistent level và các streaming level. Việc load/unload một sublevel trong cùng World không đồng nghĩa với việc tạo một World mới.

### 2.4. `ULocalPlayerSubsystem`

- Được quản lý bởi `ULocalPlayer`.
- Mỗi Local Player có thể có instance riêng.
- Phù hợp với service phụ thuộc vào người chơi local, đặc biệt trong game có split-screen hoặc nhiều local player.

Ví dụ:

- UI/navigation service của local player.
- Input-related service.
- Local player preferences đang dùng trong phiên chơi.

Đừng nhầm `ULocalPlayerSubsystem` với `APlayerController`: chúng có vai trò và lifecycle khác nhau. Một local player có thể có PlayerController trong World hiện tại, còn subsystem thuộc LocalPlayer.

### 2.5. `UEditorSubsystem`

Đây là loại dành cho Editor tooling, ví dụ:

- Công cụ hỗ trợ workflow trong Editor.
- Tự động hóa thao tác Editor.
- Service phục vụ plugin Editor.

Nếu đang viết gameplay runtime cho BattleBlaster, thường chưa cần quan tâm đến loại này.

### 2.6. Còn `UDynamicSubsystem` và `UActorSubsystem`?

Cần tránh gom mọi tên class có chữ “Subsystem” thành các lifetime scope ngang hàng.

- `UDynamicSubsystem` là một nhánh/base class phục vụ cơ chế subsystem động; không nên xem nó như một scope runtime phổ biến tương đương bốn loại chính ở trên.
- Không nên coi `UActorSubsystem` là một trong bốn loại subsystem chuẩn cần học trong lộ trình cơ bản. Hãy dựa vào API/class thực tế của phiên bản UE đang dùng trước khi thiết kế dựa trên một tên class cụ thể.

Tóm lại, để thiết kế gameplay architecture, hãy bắt đầu từ bốn scope runtime: Engine, GameInstance, World và LocalPlayer.

---

## 3. Lifetime và quan hệ với việc chuyển map

Một cách hình dung hữu ích:

```text
Engine
└── Engine Subsystem
    └── Game Instance
        ├── Game Instance Subsystem
        ├── Local Player A
        │   └── Local Player Subsystem A
        ├── Local Player B
        │   └── Local Player Subsystem B
        └── World hiện tại
            └── World Subsystem
```

Đây là sơ đồ khái niệm về phạm vi quản lý, không phải mô tả đầy đủ mọi quan hệ sở hữu nội bộ của UObject.

### Ví dụ chuyển từ Map A sang Map B

Giả sử game chạy trong một Game Instance:

```text
Game Instance X
│
├── UGameInstanceSubsystem X
│
├── World A
│   └── UWorldSubsystem A
│
└── (sau khi chuyển map)
    World B
    └── UWorldSubsystem B
```

Trong một lần chuyển map thông thường:

1. World A được teardown.
2. `UWorldSubsystem` thuộc World A được deinitialize.
3. World B được tạo và khởi tạo.
4. `UWorldSubsystem` mới được tạo cho World B.
5. `UGameInstanceSubsystem` tiếp tục tồn tại vì Game Instance vẫn là Game Instance X.

Do đó:

- Muốn service sống xuyên suốt chuyển map: cân nhắc `UGameInstanceSubsystem`.
- Muốn manager được tạo lại theo từng World: cân nhắc `UWorldSubsystem`.

Không nên nói đơn giản rằng GameMode “sống theo Level”. Chính xác hơn, GameMode thuộc một World. Trong trường hợp map thông thường, đổi map tạo World mới nên GameMode của World mới cũng được tạo lại.

---

## 4. Khai báo một Subsystem

Ví dụ dưới đây tạo một `UGameInstanceSubsystem` tên `UBBGameServiceSubsystem`.

### Header – `BBGameServiceSubsystem.h`

```cpp
#pragma once

#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "BBGameServiceSubsystem.generated.h"

UCLASS()
class BATTLEBLASTER_API UBBGameServiceSubsystem
    : public UGameInstanceSubsystem
{
    GENERATED_BODY()

public:
    virtual void Initialize(
        FSubsystemCollectionBase& Collection
    ) override;

    virtual void Deinitialize() override;

    void DoSomething();
};
```

### Source – `BBGameServiceSubsystem.cpp`

```cpp
#include "BBGameServiceSubsystem.h"

void UBBGameServiceSubsystem::Initialize(
    FSubsystemCollectionBase& Collection
)
{
    Super::Initialize(Collection);

    UE_LOG(
        LogTemp,
        Log,
        TEXT("BBGameServiceSubsystem initialized")
    );
}

void UBBGameServiceSubsystem::Deinitialize()
{
    UE_LOG(
        LogTemp,
        Log,
        TEXT("BBGameServiceSubsystem deinitialized")
    );

    Super::Deinitialize();
}

void UBBGameServiceSubsystem::DoSomething()
{
    UE_LOG(
        LogTemp,
        Log,
        TEXT("DoSomething called")
    );
}
```

### Ý nghĩa các hàm lifecycle

| Hàm | Ý nghĩa |
|---|---|
| `Initialize()` | Được gọi khi subsystem được khởi tạo |
| `Deinitialize()` | Được gọi khi subsystem kết thúc lifetime |

Hãy gọi `Super::Initialize()` và `Super::Deinitialize()` trong override thông thường.

`Initialize()` là nơi phù hợp để thiết lập trạng thái nội bộ, đăng ký delegate hoặc khởi tạo dependency. `Deinitialize()` là nơi tháo đăng ký delegate, dừng worker, giải phóng tài nguyên và ngăn callback tiếp tục truy cập object đã bị hủy.

Không nên giả định rằng mọi gameplay object khác đã sẵn sàng trong `Initialize()`. Một số object như World, Actor hoặc PlayerController có thể chưa ở trạng thái bạn mong đợi. Hãy trì hoãn phần khởi tạo phụ thuộc vào chúng đến thời điểm phù hợp.

---

## 5. Tạo các loại Subsystem khác

Cách triển khai tương tự; điểm khác biệt chính là class cha và header tương ứng.

### World Subsystem

```cpp
#pragma once

#include "CoreMinimal.h"
#include "Subsystems/WorldSubsystem.h"
#include "BBWorldManagerSubsystem.generated.h"

UCLASS()
class BATTLEBLASTER_API UBBWorldManagerSubsystem
    : public UWorldSubsystem
{
    GENERATED_BODY()

public:
    virtual void Initialize(
        FSubsystemCollectionBase& Collection
    ) override;

    virtual void Deinitialize() override;
};
```

```cpp
#include "BBWorldManagerSubsystem.h"

void UBBWorldManagerSubsystem::Initialize(
    FSubsystemCollectionBase& Collection
)
{
    Super::Initialize(Collection);

    UE_LOG(LogTemp, Log, TEXT("World manager initialized"));
}

void UBBWorldManagerSubsystem::Deinitialize()
{
    UE_LOG(LogTemp, Log, TEXT("World manager deinitialized"));

    Super::Deinitialize();
}
```

### Local Player Subsystem

```cpp
#pragma once

#include "CoreMinimal.h"
#include "Subsystems/LocalPlayerSubsystem.h"
#include "BBLocalPlayerSubsystem.generated.h"

UCLASS()
class BATTLEBLASTER_API UBBLocalPlayerSubsystem
    : public ULocalPlayerSubsystem
{
    GENERATED_BODY()
};
```

### Engine Subsystem

```cpp
#pragma once

#include "CoreMinimal.h"
#include "Subsystems/EngineSubsystem.h"
#include "BBEngineSubsystem.generated.h"

UCLASS()
class BATTLEBLASTER_API UBBEngineSubsystem
    : public UEngineSubsystem
{
    GENERATED_BODY()
};
```

Các ví dụ ngắn trên minh họa class cha. Khi triển khai thực tế, bạn có thể override `Initialize()` và `Deinitialize()` tương tự ví dụ GameInstance Subsystem.

---

## 6. Lấy Subsystem để sử dụng

Một điểm rất quan trọng:

**Scope quản lý và cách truy cập là hai chuyện khác nhau.**

Một `UGameInstanceSubsystem` được quản lý bởi GameInstance, nhưng bạn vẫn có thể lấy nó thông qua World vì World có thể truy cập GameInstance của nó.

### 6.1. Lấy GameInstance Subsystem

Từ một class có `GetGameInstance()`:

```cpp
UBBGameServiceSubsystem* Service =
    GetGameInstance()->GetSubsystem<UBBGameServiceSubsystem>();

if (Service)
{
    Service->DoSomething();
}
```

Hoặc đi từ World:

```cpp
UBBGameServiceSubsystem* Service =
    GetWorld()
        ->GetGameInstance()
        ->GetSubsystem<UBBGameServiceSubsystem>();
```

Nếu object hiện tại không có sẵn `GetGameInstance()`, có thể đi qua World context phù hợp.

### 6.2. Lấy World Subsystem

```cpp
UBBWorldManagerSubsystem* WorldManager =
    GetWorld()->GetSubsystem<UBBWorldManagerSubsystem>();

if (WorldManager)
{
    // Use WorldManager
}
```

### 6.3. Lấy Local Player Subsystem

Từ `ULocalPlayer*`:

```cpp
UBBLocalPlayerSubsystem* LocalSubsystem =
    LocalPlayer->GetSubsystem<UBBLocalPlayerSubsystem>();
```

Ví dụ đi từ PlayerController:

```cpp
APlayerController* PC = GetWorld()->GetFirstPlayerController();

if (PC)
{
    ULocalPlayer* LocalPlayer = PC->GetLocalPlayer();

    if (LocalPlayer)
    {
        UBBLocalPlayerSubsystem* LocalSubsystem =
            LocalPlayer->GetSubsystem<UBBLocalPlayerSubsystem>();
    }
}
```

Lưu ý: `GetFirstPlayerController()` và `GetLocalPlayer()` không phải lúc nào cũng phù hợp trong multiplayer hoặc split-screen. Hãy lấy đúng PlayerController/LocalPlayer theo ngữ cảnh của bạn.

### 6.4. Lấy Engine Subsystem

```cpp
UBBEngineSubsystem* EngineSubsystem =
    GEngine->GetEngineSubsystem<UBBEngineSubsystem>();
```

Cần bảo đảm `GEngine` hợp lệ trong ngữ cảnh gọi.

### 6.5. Kiểm tra null

Các API truy cập subsystem có thể trả về `nullptr` nếu owner không hợp lệ hoặc subsystem không được tạo trong ngữ cảnh hiện tại.

Ví dụ an toàn hơn:

```cpp
if (UWorld* World = GetWorld())
{
    if (UGameInstance* GI = World->GetGameInstance())
    {
        if (UBBGameServiceSubsystem* Service =
            GI->GetSubsystem<UBBGameServiceSubsystem>())
        {
            Service->DoSomething();
        }
    }
}
```

Không cần lặp lại quá nhiều lớp kiểm tra nếu ngữ cảnh đã bảo đảm object hợp lệ, nhưng đừng bỏ qua các trường hợp World hoặc LocalPlayer có thể chưa tồn tại.

---

## 7. Có cần Spawn hoặc đăng ký Subsystem vào Level không?

Thông thường là **không**.

Với Subsystem được Unreal nhận diện đúng:

1. Tạo class kế thừa đúng loại Subsystem.
2. Đặt class vào module runtime phù hợp.
3. Build project.
4. Unreal tự quản lý instance theo owner/lifecycle tương ứng.

Bạn không cần:

```cpp
SpawnActor<UBBWorldManagerSubsystem>();
```

Cách trên sai vì Subsystem không phải Actor.

Bạn cũng không cần kéo Subsystem vào Level như một Blueprint Actor.

### Có cần cấu hình GameInstance Class không?

Đối với `UGameInstanceSubsystem` thông thường, bạn không cần tạo một custom `UGameInstance` chỉ để subsystem hoạt động. Unreal tự quản lý các subsystem được đăng ký trong module.

Bạn chỉ cần custom GameInstance class khi thực sự có nhu cầu mở rộng `UGameInstance` itself hoặc muốn cấu hình logic riêng ở đó.

---

## 8. Kiểm soát việc Subsystem có được tạo hay không

Một số loại Subsystem cho phép override `ShouldCreateSubsystem()` để quyết định có tạo instance trong owner cụ thể hay không.

Ví dụ với World Subsystem:

```cpp
virtual bool ShouldCreateSubsystem(
    UObject* Outer
) const override
{
    if (!Super::ShouldCreateSubsystem(Outer))
    {
        return false;
    }

    const UWorld* World = Cast<UWorld>(Outer);

    if (!World)
    {
        return false;
    }

    return World->IsGameWorld();
}
```

Mục đích ví dụ: tránh tạo subsystem trong các World không phải game world, tùy nhu cầu.

Đây chỉ là một ví dụ chính sách. Nếu subsystem cần chạy trong Editor Preview, PIE hoặc một loại World khác, hãy điều chỉnh điều kiện cho phù hợp. Không nên mặc định mọi World không phải game world đều không cần subsystem.

---

## 9. Dependency giữa các Subsystem

Nếu một subsystem cần subsystem khác được khởi tạo trước, có thể khai báo dependency thông qua `FSubsystemCollectionBase`.

Ví dụ:

```cpp
void UBBWorldManagerSubsystem::Initialize(
    FSubsystemCollectionBase& Collection
)
{
    Collection.InitializeDependency<UBBAnotherWorldSubsystem>();

    Super::Initialize(Collection);

    // Safe to use the declared dependency after initialization.
}
```

Hãy dùng dependency declaration khi thực sự có quan hệ phụ thuộc về lifecycle. Đừng tạo dependency chỉ để truy cập một subsystem ở một thời điểm bất kỳ.

Lưu ý: dependency phải nằm trong phạm vi subsystem collection tương ứng. Không thể tùy tiện dùng cơ chế này để biến subsystem thuộc GameInstance thành subsystem thuộc World.

---

## 10. Subsystem có tự Tick không?

Không phải cứ kế thừa Subsystem là tự động có `Tick()` giống Actor.

Nếu service cần tick, hãy cân nhắc các biến thể tickable tương ứng, chẳng hạn:

- `UTickableWorldSubsystem`
- `UTickableGameInstanceSubsystem`

Ví dụ World Subsystem cần tick:

```cpp
#include "Subsystems/WorldSubsystem.h"
#include "Tickable.h"

UCLASS()
class BATTLEBLASTER_API UBBWorldTickerSubsystem
    : public UTickableWorldSubsystem
{
    GENERATED_BODY()

public:
    virtual void Tick(float DeltaTime) override;

    virtual TStatId GetStatId() const override
    {
        RETURN_QUICK_DECLARE_CYCLE_STAT(
            UBBWorldTickerSubsystem,
            STATGROUP_Tickables
        );
    }
};
```

```cpp
void UBBWorldTickerSubsystem::Tick(float DeltaTime)
{
    // Update world-level service state.
}
```

Chỉ sử dụng tick khi thật sự cần. Nếu có thể phản ứng bằng delegate, event hoặc callback thì thường không cần polling mỗi frame.

---

## 11. So sánh Subsystem với GameMode, GameState và các class gameplay

Subsystem không thay thế tất cả các class gameplay. Mỗi loại có mục đích riêng.

| Class | Vai trò chính | Lifetime / phạm vi |
|---|---|---|
| `AGameModeBase` | Luật chơi, flow trận đấu, quyết định spawn/default classes | Một World; authority/server |
| `AGameStateBase` | Trạng thái trận đấu có thể replicate cho client | Một World |
| `APlayerController` | Điều khiển và tương tác của một player với World | Theo player/controller trong World |
| `APlayerState` | Trạng thái player cần tồn tại/replicate trong trận | Theo player trong trận |
| `UGameInstanceSubsystem` | Service cấp game session | Game Instance |
| `UWorldSubsystem` | Service cấp World | World |
| `ULocalPlayerSubsystem` | Service riêng cho local player | Local Player |

### GameMode và GameState không giống nhau

- `GameMode` chứa luật và logic authority của trận đấu.
- `GameState` chứa trạng thái trận đấu cần được biết ở các client và có thể replicate.
- GameMode chỉ tồn tại phía server trong multiplayer.
- Client có thể truy cập GameState đã replicate, nhưng không có GameMode server.

Ví dụ: thời gian còn lại của trận đấu hoặc điểm số tổng có thể thuộc GameState; quy tắc điều kiện thắng có thể thuộc GameMode.

### Khi nào dùng Actor thay vì Subsystem?

Dùng Actor nếu đối tượng:

- Có vị trí hoặc rotation trong World.
- Cần collision hoặc physics.
- Cần được spawn/destroy như entity gameplay.
- Cần replicate như Actor.
- Cần có mặt trong Level hoặc được tương tác trực tiếp trong World.

Ví dụ: `ATank`, projectile, pickup, turret.

Dùng Subsystem nếu đó là service/manager không cần tồn tại như một entity có vị trí trong World.

---

## 12. Áp dụng vào BattleBlaster

Không cần tạo subsystem cho mọi manager. Hãy chọn dựa trên lifetime và trách nhiệm.

### 12.1. `UBBGameInstanceSubsystem`

Có thể dùng cho:

- Save/load service.
- Session-level game data.
- Service cần tồn tại xuyên map.
- Quản lý trạng thái runtime cấp game session.

Ví dụ: người chơi đi từ MainMenu sang Arena rồi sang Result, service này vẫn có thể tồn tại trong cùng GameInstance.

### 12.2. `UBBWorldSubsystem`

Có thể dùng cho:

- Projectile pool chỉ thuộc Arena hiện tại.
- Spawn manager.
- World interaction manager.
- Các manager cần bị hủy khi rời World.

Ví dụ: `UBBProjectilePoolSubsystem` giữ pool projectile cho World hiện tại. Khi đổi map, pool cũ được teardown cùng World cũ; World mới có pool mới.

Nếu projectile cần physics, collision và tồn tại trong gameplay, projectile vẫn nên là Actor. Subsystem chỉ quản lý việc cấp phát/tái sử dụng các Actor đó.

### 12.3. `UBBLocalPlayerSubsystem`

Có thể dùng cho:

- UI/navigation state riêng của người chơi local.
- Input-related helper.
- Các preference hoặc local-only service.

### 12.4. `UBBEngineSubsystem`

Chỉ dùng nếu thật sự cần service ở cấp engine, không phụ thuộc vào một game session hoặc World riêng. Trong BattleBlaster, có thể chưa cần loại này.

### Một cách phân chia minh họa

```text
BattleBlaster
│
├── Game Instance
│   └── UBBGameInstanceSubsystem
│       ├── Save / Load
│       └── Session-level services
│
├── Local Player
│   └── UBBLocalPlayerSubsystem
│       ├── Local UI service
│       └── Local input-related service
│
└── World
    ├── GameMode
    ├── GameState
    ├── PlayerController
    └── UBBWorldSubsystem
        ├── Projectile Pool
        └── Spawn Manager
```

Đây là gợi ý phân chia trách nhiệm, không phải cấu trúc bắt buộc. Một project nhỏ có thể chưa cần tạo các subsystem này ngay.

---

## 13. Những lỗi thiết kế nên tránh

### 13.1. Giữ reference đến Actor qua lần chuyển World

`UGameInstanceSubsystem` sống lâu hơn World. Vì vậy, nếu nó giữ raw pointer đến Actor thuộc World cũ, pointer đó có thể trở thành dangling hoặc trỏ đến object đã bị destroy/GC.

Không nên lưu reference đến Actor của World cũ trong service sống xuyên map mà không có chiến lược quản lý lifetime.

Nếu cần giữ reference UObject, hãy hiểu rõ cơ chế GC và dùng loại reference phù hợp như `TObjectPtr` trong UPROPERTY hoặc `TWeakObjectPtr` khi muốn reference yếu. Nhưng kể cả `TObjectPtr`, nó cũng không làm Actor sống qua World teardown.

### 13.2. Đưa mọi logic vào một Subsystem toàn cục

Một `UGameInstanceSubsystem` khổng lồ chứa UI, spawn, combat, audio, map, input... sẽ khó bảo trì.

Hãy chia theo trách nhiệm và lifetime thực sự cần thiết.

### 13.3. Dùng GameInstanceSubsystem cho dữ liệu chỉ thuộc một World

Nếu manager chỉ quản lý Actor hoặc object thuộc Arena hiện tại, `UWorldSubsystem` thường là lựa chọn tự nhiên hơn.

### 13.4. Dùng WorldSubsystem cho dữ liệu cần xuyên map

Khi chuyển World, instance của WorldSubsystem cũ bị deinitialize. Nếu dữ liệu phải tồn tại xuyên map, hãy đưa dữ liệu/service đó lên GameInstance scope hoặc lưu qua persistence system.

### 13.5. Cho rằng Subsystem luôn sẵn sàng mọi lúc

Subsystem được tạo theo lifecycle của owner. Nhưng Actor, PlayerController hoặc các gameplay object khác có thể chưa sẵn sàng tại thời điểm `Initialize()` chạy.

Tránh truy cập sớm vào những object phụ thuộc vào gameplay startup.

### 13.6. Không cleanup delegate hoặc worker thread

Nếu subsystem đăng ký delegate, timer, callback hoặc chạy worker thread, hãy dọn dẹp đúng cách trong `Deinitialize()`.

Đặc biệt, worker thread không được tiếp tục truy cập subsystem sau khi subsystem bắt đầu bị teardown.

---

## 14. Checklist chọn loại Subsystem

Khi chuẩn bị tạo một manager/service, tự hỏi:

1. Nó cần tồn tại xuyên qua chuyển map không?
   - Có: xem xét `UGameInstanceSubsystem`.
   - Không: xem xét `UWorldSubsystem`.

2. Nó chỉ phục vụ một local player?
   - Có: xem xét `ULocalPlayerSubsystem`.

3. Nó thực sự cần tồn tại ở cấp engine?
   - Có: xem xét `UEngineSubsystem`.

4. Nó có Transform, collision, physics, replication hoặc cần spawn vào World?
   - Có: có thể nên là `AActor`, không phải Subsystem.

5. Nó chỉ chứa luật chơi của trận đấu?
   - Xem xét `AGameModeBase`.

6. Nó chứa trạng thái trận đấu cần replicate?
   - Xem xét `AGameStateBase`.

7. Nó cần Tick mỗi frame?
   - Cân nhắc tickable subsystem, nhưng trước tiên xem có thể dùng event/delegate thay thế không.

---

## 15. Tóm tắt nhanh

| Nhu cầu | Nên xem xét |
|---|---|
| Service sống qua nhiều map trong cùng GameInstance | `UGameInstanceSubsystem` |
| Manager chỉ tồn tại trong một World | `UWorldSubsystem` |
| Service riêng cho từng local player | `ULocalPlayerSubsystem` |
| Service cấp engine | `UEngineSubsystem` |
| Tool phục vụ Unreal Editor | `UEditorSubsystem` |
| Luật chơi authoritative | `AGameModeBase` |
| Trạng thái trận đấu replicate | `AGameStateBase` |
| Entity có vị trí/collision/physics | `AActor` |

**Ba điều quan trọng nhất cần nhớ:**

1. Subsystem được quản lý tự động theo lifetime của owner; thường không cần SpawnActor hay đặt vào Level.
2. Scope quản lý và cách truy cập là hai chuyện khác nhau. Bạn có thể lấy GameInstance Subsystem thông qua `GetWorld()->GetGameInstance()`.
3. `UWorld` không đồng nghĩa với một `ULevel`. Streaming sublevel trong cùng World không nhất thiết tạo lại WorldSubsystem.

---

## 16. Tài liệu tham khảo

- [Unreal Engine Documentation – Programming Subsystems](https://dev.epicgames.com/documentation/en-us/unreal-engine/programming-subsystems-in-unreal-engine)
- [Unreal Engine API – USubsystem](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/Engine/Subsystems/USubsystem)
- [Unreal Engine API – UGameInstanceSubsystem](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/Engine/Subsystems/UGameInstanceSubsystem)
- [Unreal Engine API – UWorldSubsystem](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/Engine/Subsystems/UWorldSubsystem)
- [Unreal Engine API – ULocalPlayerSubsystem](https://dev.epicgames.com/documentation/en-us/unreal-engine/API/Runtime/Engine/Subsystems/ULocalPlayerSubsystem)

> API cụ thể có thể thay đổi giữa các phiên bản UE. Khi triển khai trong project, hãy đối chiếu với phiên bản engine đang sử dụng.
