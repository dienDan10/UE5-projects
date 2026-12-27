# GameLog

Plugin nhỏ cho UE 5.6: ghi `UE_LOG` ra một file riêng cho mỗi phiên chơi, chia folder theo ngày.

## Cài đặt

1. Chép folder `GameLog` vào `<Project>/Plugins/`.
2. Chép `GameLogStarter.h` và `GameLogStarter.cpp` vào `Source/<TênGame>/`.
3. Trong `<TênGame>.Build.cs`, thêm `"GameLog"` vào `PublicDependencyModuleNames`.
4. Đóng Editor, chuột phải file `.uproject` > Generate Visual Studio project files, rồi build lại.

## Sử dụng

```cpp
#include "GameLog.h"

GAME_LOG(LogTemp, Warning, TEXT("Lost target: %s"), *GetName());
```

`GAME_LOG` chỉ là `UE_LOG` có thêm tên hàm và số dòng. `UE_LOG` thường vẫn được ghi vào file.

## Kết quả

    Saved/Logs/2026-12-27/Session_21-05-33_7F3A2C/Game.log

- Trong Editor: mỗi lần bấm Play là một file.
- Bản build Development: mỗi lần mở .exe là một file, `Saved` nằm trong folder game đã đóng gói.

## Test

1. Bấm Play, dừng lại, mở `Game.log` và tìm `Hello from GameLog`.
2. Package bản **Development**, chạy .exe, kiểm tra file và cửa sổ console.
3. Trong bản Development, mở console của game (phím `~`), gõ `debug crash`, rồi xem các dòng log cuối cùng có trong `Game.log` không.

## Giới hạn

- Log xuất hiện trước khi `FGameLog::Start` chạy chỉ có trong file mặc định của UE.
- Nếu Play với nhiều client trong cùng một process, chúng dùng chung một file, và file đóng khi client đầu tiên thoát.
- Bản Shipping mặc định tắt `UE_LOG`, nên file sẽ không có nội dung. Cần `bUseLoggingInShipping = true` trong `<TênGame>.Target.cs`; việc này có thể không chạy được với engine cài từ Epic Launcher.
