# Đồ án Cấu trúc dữ liệu và giải thuật

Đây là bài làm của mình cho môn Cấu trúc dữ liệu và giải thuật. Mình viết cả hai phần bằng C++, từ các bài tập trên lớp đến bài toán tìm đường đi trong trò Rắn và Thang.

## Phần 1 – 12 bài tập C++

Mình để mỗi bài trong một file `.cpp` riêng ở thư mục [Phan-1/src](Phan-1/src/).

- **Bài 1–4** gồm Tháp Hà Nội, tính tổ hợp và liệt kê hoán vị. Riêng bài Tháp Hà Nội, mình dùng [đệ quy ở bài 1](Phan-1/src/P1_Bai01.cpp) rồi làm lại bằng [ngăn xếp ở bài 4](Phan-1/src/P1_Bai04.cpp).
- **Bài 5–9** là các bài về sắp xếp. Mình cài đặt Selection Sort, Insertion Sort, Bubble Sort và Quick Sort, sau đó [so sánh thời gian chạy](Phan-1/src/P1_Bai09.cpp) của cả bốn thuật toán.
- Ở **bài 10–12**, mình cài đặt ngăn xếp bằng mảng và danh sách liên kết, rồi dùng ngăn xếp để chuyển biểu thức trung tố sang hậu tố và tính giá trị biểu thức hậu tố.

Để chạy thử, bạn mở riêng bài muốn xem trong Dev-C++, chọn chuẩn C++11 trở lên rồi nhấn F11. Nhớ chạy trong thư mục `src` để chương trình đọc được file đầu vào. Ví dụ, muốn đổi số đĩa của bài Tháp Hà Nội, bạn sửa [intest1.txt](Phan-1/src/intest1.txt), chạy bài 1 rồi xem kết quả trong [outtest1.txt](Phan-1/src/outtest1.txt).

Mình để [hướng dẫn chi tiết](Phan-1/HUONG_DAN.txt), [93 bộ test gốc](Phan-1/tests_goc/) và [file kiểm tra](Phan-1/kiem_tra.py) trong thư mục phần 1.

## Phần 2 – Rắn và Thang

Từ ô số 1, cần tung xúc xắc ít nhất bao nhiêu lần để đến đúng ô 100?

Mình coi mỗi ô trên bàn cờ là một đỉnh. Từ ô đang đứng, mình xét lần lượt các mặt xúc xắc từ 1 đến 6. Nếu gặp chân thang hoặc đầu rắn thì đi luôn đến đầu bên kia trong cùng lượt đó.

Ví dụ, ở [test 1](Phan-2/intest1.txt), nếu tung được 2 điểm ngay lượt đầu thì từ ô 1 mình đến ô 3, rồi leo thang lên ô 22. Vậy là chỉ mất một lượt để đi từ ô 1 đến ô 22.

Vì mỗi lần di chuyển như vậy đều tính là một lượt, mình dùng BFS với hàng đợi vòng để xét lần lượt các ô có thể đến sau 1 lượt, 2 lượt, 3 lượt… Lần đầu tìm thấy ô 100 là lúc biết số lượt ít nhất. Mình lưu lại ô trước đó và mặt xúc xắc để in ra [đường đi đủ 6 lượt của test 1](Phan-2/outtest1.txt).

### Cách chạy phần 2

Mình để [main.cpp](Phan-2/main.cpp) và 10 bộ test trong cùng thư mục [Phan-2](Phan-2/). Nếu máy đã có g++, bạn mở PowerShell ở thư mục này và chạy thử test 1 bằng hai lệnh sau.

```powershell
g++ -std=c++11 main.cpp -o main.exe
.\main.exe 1
```

Để chạy cả 10 test, dùng `.\main.exe` không kèm số phía sau. Chương trình sẽ ghi đè các file từ `outtest1.txt` đến `outtest10.txt`. Test 4 là trường hợp không thể về đích, còn các test 8–10 dùng để kiểm tra dữ liệu đầu vào bị sai.

## Tải file gốc

[Phần 1 – 12 bài tập C++](Phan-1/CPP_12_Bai_Theo_Code_Mau.zip?raw=true) · [Phần 2 – Rắn và Thang](Phan-2/codedoanp2_RanVaThang.zip?raw=true)
