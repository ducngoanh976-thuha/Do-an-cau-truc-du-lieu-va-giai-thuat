# Đồ án cấu trúc dữ liệu và giải thuật

| Phần | Nội dung | Mã nguồn | Tệp gốc |
| --- | --- | --- | --- |
| [Phần 1](Phan-1/) | 12 bài tập C++ và 93 bộ kiểm thử | [Các bài 01–12](Phan-1/src/) | [Tải ZIP phần 1](Phan-1/CPP_12_Bai_Theo_Code_Mau.zip?raw=true) |
| [Phần 2](Phan-2/) | Bài toán Rắn và Thang với 10 bộ dữ liệu mẫu | [main.cpp](Phan-2/main.cpp) | [Tải ZIP phần 2](Phan-2/codedoanp2_RanVaThang.zip?raw=true) |

## Phần 1 · Bài tập C++

- **Bài 01–04** giải bài toán Tháp Hà Nội, tính tổ hợp và liệt kê hoán vị bằng đệ quy, quay lui hoặc ngăn xếp.
- **Bài 05–09** cài đặt và so sánh bốn thuật toán sắp xếp gồm chọn, chèn, nổi bọt và sắp xếp nhanh.
- **Bài 10–12** cài đặt ngăn xếp, chuyển biểu thức trung tố sang hậu tố và tính giá trị biểu thức hậu tố.

Mỗi tệp `.cpp` là một chương trình riêng. Biên dịch với C++11 trở lên và chạy trong thư mục [Phan-1/src](Phan-1/src/). Ví dụ, [bài 01](Phan-1/src/P1_Bai01.cpp) đọc `intest1.txt` và ghi `outtest1.txt`.

[Hướng dẫn chạy](Phan-1/HUONG_DAN.txt) · [Bộ kiểm thử gốc](Phan-1/tests_goc/) · [Chương trình kiểm tra](Phan-1/kiem_tra.py)

## Phần 2 · Rắn và Thang

Chương trình dùng tìm kiếm theo chiều rộng (BFS) với hàng đợi vòng để tìm số lần tung xúc xắc ít nhất từ ô 1 đến đúng ô 100. Mỗi lượt chỉ đi qua tối đa một con rắn hoặc một chiếc thang.

Với [dữ liệu mẫu 1](Phan-2/intest1.txt), người chơi có thể về đích sau **6 lượt**. Hai lượt đầu đi lên thang từ ô 3 đến ô 22 rồi từ ô 28 đến ô 76. Bốn lượt tiếp theo đều tung được 6 điểm. [Xem đường đi từng lượt](Phan-2/outtest1.txt).

### Chạy trên Windows với g++

Mở PowerShell trong thư mục `Phan-2`. Các lệnh sau biên dịch chương trình và chạy riêng bộ dữ liệu số 1.

```powershell
g++ -std=c++11 main.cpp -o main.exe
.\main.exe 1
```

Chạy `.\main.exe` để xử lý cả 10 bộ dữ liệu. Chương trình sẽ ghi đè các tệp kết quả `outtest1.txt` đến `outtest10.txt`. Bộ số 4 minh họa trường hợp không có đường về đích. Các bộ 8–10 kiểm tra cách chương trình xử lý dữ liệu không hợp lệ.
