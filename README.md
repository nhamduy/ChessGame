# ĐỒ ÁN LẬP TRÌNH HƯỚNG ĐỐI TƯỢNG (OOP C++20) 
## CHỦ ĐỀ 35: HỆ THỐNG MÔ PHỎNG TRÒ CHƠI CỜ VUA (CHESS SIMULATION ENGINE) 

## 1. Giới thiệu dự án 
Dự án tập trung xây dựng một hệ thống mô phỏng bàn cờ vua tương tác trên giao diện dòng lệnh (CLI). Chương trình áp dụng triệt để các kỹ thuật **Modern C++ (chuẩn C++20)**, nguyên tắc quản lý tài nguyên **RAII**, hệ thống phân cấp kế thừa đa hình, các mẫu thiết kế hướng đối tượng (**Factory Method**, **Strategy Pattern**) cùng cơ chế an toàn ngoại lệ mạnh mẽ (**Strong Exception Guarantee** với tự động phục hồi bàn cờ khi Vua bị chiếu). 
 
## 2. Thông tin nhóm phát triển & Phân công vai trò 

* **Học phần**: Lập trình hướng đối tượng (OOP) 
* **Chủ đề**: 35 — Mô phỏng trò chơi cờ / Board game 
* **Danh sách thành viên**: 

| STT |       Họ và tên      | Mã sinh viên |   Vai trò   | Phụ trách chính trong dự án | 
|  1  |     Nhâm Thái Duy    |              | Nhóm trưởng | Quản trị Repo/PR, CMake, Lõi điều phối `Game`, `Player`, `Move`, `PieceFactory` | 
|  2  | Nguyễn Trọng Tân Huy |              | Thành viên  | Lõi `GamePiece`, `King`, `Rook`, `Pawn`, `Board` | 
|  3  |   Trần Trung Chiến   |              | Thành viên  | `Position`, `Queen`, `Bishop`, `Knight`, `GameExceptions`, cơ chế RAII `MoveRollbackGuard`, `RuleStrategy` | 
|  4  |    Quách Minh Tuấn   |              | Thành viên  | Quản lý File I/O `ReplayStorage`, thống kê STL/Lambda, kịch bản kiểm thử Demo, `main.cpp`, Sơ đồ UML & `README.md` | 

## 3. Cấu trúc thư mục ban đầu 

. 
├── CMakeLists.txt # File cấu hình biên dịch Modern CMake (chuẩn C++20) 
├── .gitignore # Bộ lọc loại trừ thư mục build, file rác IDE & file thực thi 
├── README.md # Tài liệu tổng quan, phân công và hướng dẫn sử dụng 
│ 
├── include/ # Thư mục chứa các tệp tiêu đề (.h) 
├── src/ # Thư mục chứa mã nguồn triển khai (.cpp)
├── data/ # Thư mục chứa dữ liệu ván cờ mẫu
├── tests/ # Test/kịch bản kiểm tra nếu có
├── docs/ # Thư mục tài liệu, đặc tả kiến trúc và sơ đồ UML
└── main.cpp