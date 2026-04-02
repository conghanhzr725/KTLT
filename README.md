# Kỹ Thuật Lập Trình (KTLT) C++11

## Mục Tiêu Cốt Lõi

Kho lưu trữ này được xây dựng dựa trên 3 trụ cột kỹ thuật chính:

1. **Phương pháp lập trình (MO - Analysis, Design, Test)**
   - Thiết kế chương trình theo quy trình Top-down.
   - Áp dụng nguyên tắc Clean Code (đặt tên rõ nghĩa, mỗi hàm một nhiệm vụ, nguyên tắc DRY).
   - Kiểm thử có hệ thống: bắt buộc chạy tối thiểu 2 bộ test (1 case bình thường + 1 case biên) và so sánh với expected output.

2. **Kỹ thuật lập trình & Khai phá dữ liệu**
   - Thao tác File I/O (txt, csv) kèm kiểm tra và xử lý lỗi chặt chẽ.
   - Xử lý chuỗi (parse CSV, normalize văn bản, tokenization).
   - Validate dữ liệu, xử lý chính xác missing data (NA, NaN).
   - Cấu trúc dữ liệu và thuật toán xử lý mảng (Prefix sum, Sliding window, Two pointers, Rolling mean/max, Kadane's algorithm, LIS).

3. **Tổ chức chương trình**
   - Xây dựng Data Pipeline rõ ràng: `Read` → `Process` → `Write`.
   - Tách module theo luồng chức năng.

## Lộ Trình 10 Tuần (Trạng Thái)

- **Tuần 1:** File I/O + String cơ bản + Pipeline MO.
-  **Tuần 2:** Mảng 1D + Đa thức + Thống kê mô tả.
-  **Tuần 3:** Prefix Sum 1D + Tối ưu truy vấn.
-  **Tuần 4:** Kadane + LIS O(n²) + Tư duy dãy con.
-  **Tuần 5:** Two Pointers / Sliding Window + Rolling Mean.
-  **Tuần 6 - 10:** *(Đang cập nhật...)*

## Bài Tập Lớn (Đề Tài 3)
**Hệ thống quản lý điểm và phân tích học lực sinh viên (Lĩnh vực: Giáo dục & Học vụ)**

Dự án tổng hợp thực hành các kỹ thuật đã học để phân tích kết quả học tập của sinh viên qua nhiều kỳ:
- **Tổ chức dữ liệu:** Áp dụng Struct lồng nhau 3 cấp (`Cohort` → `Student` → `Grade`).
- **Phân tích thao tác:** Đọc file CSV, validate tín chỉ và điểm, tính GPA và phân loại học lực với các thao tác chuỗi.
- **Khám phá và xử lý (Thuật toán):**
  - Tìm chuỗi kỳ học có GPA tăng liên tiếp dài nhất (dãy con tăng dài nhất).
  - Dùng *Sliding Window* để tính GPA trung bình trượt nhằm phát hiện xu hướng sụt giảm.
  - Áp dụng *Prefix Sum 1D* truy vấn tổng tín chỉ tích lũy trong $O(1)$.
  - Tìm đoạn kỳ học có tổng điểm tích cực cao nhất (Dãy con - Kadane).
- **Thống kê:** Tính Mean, Std, Min, Max và chuẩn hóa dữ liệu với Z-score.

## Quy Chẩn Bắt Buộc Trong Từng Source Code
- Bắt buộc kiểm tra lỗi khi mở file (In thông báo lỗi ra `cerr` và `return 1` khi thất bại).
- Xử lý số thực: Bắt buộc sử dụng `fixed` và `setprecision` (mặc định là 6 chữ số thập phân nếu đề bài không yêu cầu khác).
- Dữ liệu trống (Missing data): Chấp nhận các ô trống, 'NA', 'NaN' (không phân biệt hoa/thường). KHÔNG dùng `-1` làm cờ đánh dấu missing.
