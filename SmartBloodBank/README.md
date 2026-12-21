# SmartBloodBank — Giai đoạn 1 (bộ khung chung)
Đồ án C++17, mô phỏng dữ liệu (không dùng cho lâm sàng). Chưa có lưu trữ bền vững, đăng nhập, Max Flow hay DAG trực quan. Kho minh họa hồng cầu; ma trận có hai chế phẩm.

## 1. Mở trên Ubuntu 22.04 / VS Code
Giải nén, vào thư mục SmartBloodBank. Cài công cụ:
```bash
sudo apt update
sudo apt install build-essential cmake git -y
code .
```

## 2. Kiểm thử thuật toán (chưa cần Crow)
```bash
cmake -S . -B build -DBUILD_WEB=OFF
cmake --build build
ctest --test-dir build --output-on-failure
```
Hoặc chỉ G++:
```bash
g++ -std=c++17 -Wall -Wextra -Iinclude src/blood.cpp src/inventory.cpp src/allocation.cpp tests/test_engine.cpp -o test_engine
./test_engine
```

## 3. Khởi chạy web cục bộ
```bash
mkdir -p external
git clone --depth 1 --branch v1.2.1.2 https://github.com/CrowCpp/Crow.git external/Crow
git clone --depth 1 --branch asio-1-30-2 https://github.com/chriskohlhoff/asio.git external/asio
cmake -S . -B build -DBUILD_WEB=ON
cmake --build build -j2
./build/bloodbank_web
```
Mở http://localhost:8080 . Hãy chạy executable từ thư mục dự án. Chỉ lắng nghe localhost.
Phần lõi đã biên dịch và chạy test bằng G++; Crow/Asio và CMake chưa có trong môi trường tạo bộ khung, vì vậy phần Web chưa được kiểm thử tích hợp ở đó.

## 4. Phân công và mốc bàn giao tiếp theo
| Nhánh | Thành viên | File chính | Mốc tiếp theo |
|---|---|---|---|
| feature/blood | TV1 | include/blood.hpp, src/blood.cpp | Tạo DAG Hasse 3-bit, BFS/DFS, kiểm thử quy tắc |
| feature/inventory | TV2 | include/inventory.hpp, src/inventory.cpp | Tìm/xóa túi theo ID, cảnh báo, tối ưu FEFO |
| feature/allocation | TV3 | include/allocation.hpp, src/allocation.cpp | Max Flow độc lập và benchmark với Greedy |
| feature/web | TV4 | src/main.cpp, static/index.html, CMakeLists.txt | Tích hợp API, SQLite, lịch sử và dashboard |
Mỗi thành viên thêm test riêng trong tests/ (tránh sửa cùng một file), thống nhất contract trước khi thay đổi header.

## 5. Contract thống nhất
- Mã nhóm máu: 0 O-, 1 A-, 2 B-, 3 AB-, 4 O+, 5 A+, 6 B+, 7 AB+.
- Ngày nguyên tương đối: bắt đầu ngày 0; túi chỉ khả dụng khi expiryDay > today.
- Ưu tiên giả lập 1–3, số lớn hơn ưu tiên cao hơn; cùng ưu tiên: ID nhỏ hơn trước.
- Greedy mẫu: nhóm chính xác trước; sau đó chọn hạn gần nhất trong nhóm tương thích; chỉ cấp nếu có đủ đơn vị, thiếu thì giữ nguyên hàng đợi. Không phải chỉ định y tế.
- FEFO dùng Min-Heap theo nhóm; bản mẫu giữ túi hết hạn để hiển thị đến khi loại. peekFEFO sao chép heap để giữ nguyên trạng thái; đây là điểm cần tối ưu ở TV2.
- C++ giữ dữ liệu trong RAM; khi dừng app sẽ mất thay đổi. Không nhập tên hoặc thông tin bệnh nhân thật.
- API: GET /api/state, GET /api/matrix/0 hoặc /1; POST /api/bags/{group}/{days}, /api/requests/{group}/{priority}/{units}, /api/process, /api/advance, /api/discard.

## 6. GitHub
TV4 (hoặc trưởng nhóm) tạo repository rỗng SmartBloodBank trên GitHub, mời 3 thành viên khác. Tại thư mục dự án:
```bash
git init -b main
git add .
git commit -m "Initialize C++ Smart Blood Bank"
git remote add origin https://github.com/TEN_TAI_KHOAN/SmartBloodBank.git
git push -u origin main
```
Mỗi người clone và tạo nhánh của mình (ví dụ TV1):
```bash
git clone https://github.com/TEN_TAI_KHOAN/SmartBloodBank.git
cd SmartBloodBank
git switch -c feature/blood
# sau khi sửa code và kiểm thử
git add include/blood.hpp src/blood.cpp
git commit -m "Implement blood compatibility module"
git push -u origin feature/blood

dsdf

dfdfsdfsfdsfsdfsdf

dfsdofihsodfhioshdfoh
```
Tạo Pull Request về main. Không push trực tiếp lên main sau khi khởi tạo.
ddfhdifhkddfjdhfk
