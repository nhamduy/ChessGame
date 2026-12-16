# ĐỒ ÁN LẬP TRÌNH HƯỚNG ĐỐI TƯỢNG (OOP C++20) 
## CHỦ ĐỀ 35: HỆ THỐNG MÔ PHỎNG TRÒ CHƠI CỜ VUA (CHESS SIMULATION ENGINE) 

## 1. Giới thiệu dự án 
Dự án tập trung xây dựng một hệ thống mô phỏng bàn cờ vua tương tác trên giao diện dòng lệnh (CLI). Chương trình áp dụng triệt để các kỹ thuật **Modern C++ (chuẩn C++20)**, nguyên tắc quản lý tài nguyên **RAII**, hệ thống phân cấp kế thừa đa hình, các mẫu thiết kế hướng đối tượng (**Factory Method**, **Strategy Pattern**) cùng cơ chế an toàn ngoại lệ mạnh mẽ (**Strong Exception Guarantee** với tự động phục hồi bàn cờ khi Vua bị chiếu). 
 
## 2. Thông tin nhóm phát triển & Phân công vai trò 

* **Học phần**: Lập trình hướng đối tượng (OOP) 
* **Chủ đề**: 35 — Mô phỏng trò chơi cờ / Board game 
* **Danh sách thành viên**: 

| STT |       Họ và tên      | Mã sinh viên |   Vai trò   | Phụ trách chính trong dự án | 
| :-: | :--- | :-: | :--- | :--- |
|  1  |     Nhâm Thái Duy    |              | Nhóm trưởng | Quản trị Repo/PR, CMake, Lõi điều phối `Game`, `Player`, `Move`, `PieceFactory` | 
|  2  | Nguyễn Trọng Tân Huy |              | Thành viên  | Lõi `GamePiece`, `King`, `Rook`, `Pawn`, `Board` | 
|  3  |   Trần Trung Chiến   |              | Thành viên  | `Position`, `Queen`, `Bishop`, `Knight`, `GameExceptions`, cơ chế RAII `MoveRollbackGuard`, `RuleStrategy` | 
|  4  |    Quách Minh Tuấn   |              | Thành viên  | Quản lý File I/O `ReplayStorage`, thống kê STL/Lambda, kịch bản kiểm thử Demo, `main.cpp`, Sơ đồ UML & `README.md` | 

## 3. Cấu trúc thư mục ban đầu 

```text
. 
├── CMakeLists.txt              # File cấu hình biên dịch Modern CMake (chuẩn C++20) 
├── .gitignore                  # Bộ lọc loại trừ thư mục build, file rác IDE & file thực thi 
├── README.md                   # Tài liệu tổng quan, phân công và hướng dẫn sử dụng 
│ 
├── include/                    # Thư mục chứa các tệp tiêu đề (.h) 
│   ├── Position.h              # Value-type tọa độ bàn cờ (a1..h8) & nạp chồng toán tử
│   ├── GameExceptions.h        # Hệ thống lớp ngoại lệ tùy chỉnh (GameException, FileIOException,...)
│   ├── GamePiece.h             # Lớp cơ sở trừu tượng đa hình cho quân cờ
│   ├── King.h                  # Lớp quân Vua
│   ├── Queen.h                 # Lớp quân Hậu
│   ├── Rook.h                  # Lớp quân Xe
│   ├── Bishop.h                # Lớp quân Tượng
│   ├── Knight.h                # Lớp quân Mã
│   ├── Pawn.h                  # Lớp quân Tốt
│   ├── PieceFactory.h          # Factory Method khởi tạo quân cờ
│   ├── Board.h                 # Quản lý bàn cờ 8x8 bằng std::vector<std::unique_ptr<GamePiece>>
│   ├── Move.h                  # Biểu diễn nước đi và lịch sử nước đi
│   ├── Player.h                # Thông tin người chơi
│   ├── RuleStrategy.h          # Strategy Pattern (StandardRuleStrategy, CasualPracticeRuleStrategy)
│   ├── Game.h                  # Lõi điều phối ván đấu & cơ chế RAII MoveRollbackGuard
│   └── ReplayStorage.h         # Giao diện đọc/ghi trạng thái ván đấu qua File Stream
│
├── src/                        # Thư mục chứa mã nguồn triển khai (.cpp)
│   ├── Position.cpp
│   ├── GamePiece.cpp
│   ├── King.cpp
│   ├── Queen.cpp
│   ├── Rook.cpp
│   ├── Bishop.cpp
│   ├── Knight.cpp
│   ├── Pawn.cpp
│   ├── PieceFactory.cpp
│   ├── Board.cpp
│   ├── Move.cpp
│   ├── Player.cpp
│   ├── RuleStrategy.cpp
│   ├── Game.cpp
│   └── ReplayStorage.cpp
│
├── data/                       # Thư mục chứa dữ liệu ván cờ mẫu
│   ├── sample_replay.txt       # Dữ liệu văn bản mẫu lưu trữ
│   └── match_snapshot.txt      # Dữ liệu trạng thái ván đấu mẫu phục vụ kiểm thử File I/O
│
├── docs/                       # Thư mục tài liệu, đặc tả kiến trúc và sơ đồ UML
│   └── class_diagram.puml      # Mã nguồn sơ đồ lớp UML (PlantUML)
│
└── main.cpp
```

## 4. Hướng dẫn biên dịch và chạy Demo
Yêu cầu môi trường
- Chuẩn ngôn ngữ: C++20
- Trình biên dịch: GCC 10+, Clang 12+, hoặc MSVC 2019+
- Công cụ build: CMake phiên bản 3.16 trở lên

Các bước biên dịch và thực thi (CMake)
Mở terminal tại thư mục gốc của dự án và chạy các lệnh sau:
```bash
# 1. Tạo thư mục build và cấu hình dự án
cmake -S . -B build

# 2. Biên dịch mã nguồn
cmake --build build

# 3. Chạy chương trình
# Trên Linux / macOS / MSYS2:
./build/ChessGame

# Trên Windows (CMD / PowerShell / Visual Studio):
.\build\Debug\ChessGame.exe
```
## 5. Kịch bản kiểm thử & Demo (Use Cases)
Khi chạy chương trình, hàm runAutomatedArchitectureDemo() trong main.cpp sẽ tự động thực thi 5 kịch bản (Use Cases) để kiểm chứng toàn bộ yêu cầu kỹ thuật OOP:

- UC-01 — Khởi tạo bàn cờ & Đa hình: Tạo các quân cờ qua PieceFactory, lưu trữ bằng `std::vector<std::unique_ptr<GamePiece>>` và kiểm tra di chuyển hợp lệ/không hợp lệ.

- UC-02 — An toàn ngoại lệ & Hoàn tác (Strong Exception Guarantee): Thực hiện nước đi khiến Vua bị chiếu, kích hoạt KingInCheckException và tự động phục hồi bàn cờ qua MoveRollbackGuard.

- UC-03 & UC-04 — Chuyển đổi Strategy & Thống kê STL: Thay đổi chiến lược luật chơi tại thời điểm chạy (StandardRuleStrategy ↔ CasualPracticeRuleStrategy), tính điểm vật chất và thống kê nước đi bằng `<algorithm>`, `<numeric>`, std::map và Lambda.

- UC-05 — Lưu trữ File I/O & Xử lý lỗi tệp: Xuất trạng thái ván đấu ra tệp match_snapshot.txt, khôi phục lại ván cờ bằng ReplayStorage::loadGame(), đồng thời kiểm thử bắt ngoại lệ FileIOException khi đọc tệp không tồn tại.