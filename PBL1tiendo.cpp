#include <iostream>
#include <string>
#include <fstream>
#include <iomanip>

using namespace std;

// =========================================================================
// 1. LOP CO SO: NGUOI (Ap dung Ke thua & Da hinh voi ham ao virtual)
// =========================================================================
class Nguoi {
protected:
    int id;
    string hoTen;
    string soDT;

public:
    Nguoi() : id(0) {}
    Nguoi(int id, string ten, string sdt) : id(id), hoTen(ten), soDT(sdt) {}
    virtual ~Nguoi() {}

    int getId() const { return id; }
    string getHoTen() const { return hoTen; }
    string getSoDT() const { return soDT; }

    void setHoTen(string ten) { hoTen = ten; }
    void setSoDT(string sdt) { soDT = sdt; }

    virtual int getLoai() const = 0; // 1: KhachHang, 2: NhanVien
    virtual void nhap() {
        cout << "Nhap ID: ";
        cin >> id;
        cin.ignore();
        cout << "Nhap ho ten: ";
        getline(cin, hoTen);
        cout << "Nhap so dien thoai: ";
        getline(cin, soDT);
    }

    virtual void xuat() const {
        cout << left << setw(6) << id
             << left << setw(22) << hoTen
             << left << setw(14) << soDT;
    }

    virtual void ghiFile(ofstream& out) const = 0;
};

// Lop ke thua 1: KhachHang
class KhachHang : public Nguoi {
private:
    string diaChi;
    int diemTichLuy;

public:
    KhachHang() : diemTichLuy(0) {}
    KhachHang(int id, string ten, string sdt, string dc, int diem)
        : Nguoi(id, ten, sdt), diaChi(dc), diemTichLuy(diem) {}

    int getLoai() const override { return 1; }
    void congDiem(int diem) { diemTichLuy += diem; }

    void nhap() override {
        Nguoi::nhap();
        cout << "Nhap dia chi giao hang: ";
        getline(cin, diaChi);
        diemTichLuy = 0;
    }

    void suaThongTin() {
        cin.ignore();
        cout << "Nhap ho ten moi (" << hoTen << "): ";
        getline(cin, hoTen);
        cout << "Nhap SDT moi (" << soDT << "): ";
        getline(cin, soDT);
        cout << "Nhap dia chi moi (" << diaChi << "): ";
        getline(cin, diaChi);
    }

    void xuat() const override {
        cout << left << setw(12) << "[KhachHang]";
        Nguoi::xuat();
        cout << left << setw(24) << diaChi
             << "Diem: " << diemTichLuy << "\n";
    }

    void ghiFile(ofstream& out) const override {
        out << 1 << "\n" << id << "\n" << hoTen << "\n"
            << soDT << "\n" << diaChi << "\n" << diemTichLuy << "\n";
    }
};

// Lop ke thua 2: NhanVien
class NhanVien : public Nguoi {
private:
    string chucVu;
    double luongCoBan;

public:
    NhanVien() : luongCoBan(0) {}
    NhanVien(int id, string ten, string sdt, string cv, double luong)
        : Nguoi(id, ten, sdt), chucVu(cv), luongCoBan(luong) {}

    int getLoai() const override { return 2; }

    void nhap() override {
        Nguoi::nhap();
        cout << "Nhap chuc vu: ";
        getline(cin, chucVu);
        cout << "Nhap luong co ban: ";
        cin >> luongCoBan;
    }

    void xuat() const override {
        cout << left << setw(12) << "[NhanVien]";
        Nguoi::xuat();
        cout << left << setw(24) << chucVu
             << "Luong: " << fixed << setprecision(0) << luongCoBan << "\n";
    }

    void ghiFile(ofstream& out) const override {
        out << 2 << "\n" << id << "\n" << hoTen << "\n"
            << soDT << "\n" << chucVu << "\n"
            << fixed << setprecision(0) << luongCoBan << "\n";
    }
};

// =========================================================================
// 2. LOP SAN PHAM: DIEN THOAI
// =========================================================================
class DienThoai {
private:
    int id;
    string ten;
    string hang;
    double gia;
    int soLuong;

public:
    DienThoai() : id(0), gia(0), soLuong(0) {}
    DienThoai(int id, string ten, string hang, double gia, int sl)
        : id(id), ten(ten), hang(hang), gia(gia), soLuong(sl) {}

    int getId() const { return id; }
    string getTen() const { return ten; }
    string getHang() const { return hang; }
    double getGia() const { return gia; }
    int getSoLuong() const { return soLuong; }

    void setSoLuong(int sl) { soLuong = sl; }

    void nhap() {
        cout << "Nhap ID dien thoai: ";
        cin >> id;
        cin.ignore();
        cout << "Nhap ten dien thoai: ";
        getline(cin, ten);
        cout << "Nhap hang (Apple, Samsung, Xiaomi, Oppo): ";
        getline(cin, hang);
        cout << "Nhap gia ban (VND): ";
        cin >> gia;
        cout << "Nhap so luong ton kho: ";
        cin >> soLuong;
    }

    void sua() {
        cin.ignore();
        cout << "Nhap ten moi (" << ten << "): ";
        getline(cin, ten);
        cout << "Nhap hang moi (" << hang << "): ";
        getline(cin, hang);
        cout << "Nhap gia moi (" << fixed << setprecision(0) << gia << "): ";
        cin >> gia;
        cout << "Nhap ton kho moi (" << soLuong << "): ";
        cin >> soLuong;
    }

    void xuat() const {
        cout << left << setw(6) << id
             << left << setw(22) << ten
             << left << setw(12) << hang
             << right << setw(16) << fixed << setprecision(0) << gia
             << right << setw(10) << soLuong << "\n";
    }
};

// =========================================================================
// 3. LOP GIAO DICH: DON HANG TRUC TUYEN
// =========================================================================
class DonHang {
private:
    int maDH;
    int idKhachHang;
    int idDienThoai;
    int soLuongMua;
    double tongTien;
    string trangThai; // "Cho xac nhan", "Dang giao", "Hoan thanh"

public:
    DonHang() : maDH(0), idKhachHang(0), idDienThoai(0), soLuongMua(0), tongTien(0) {}
    DonHang(int mdh, int idKH, int idDT, int sl, double tong, string tt = "Cho xac nhan")
        : maDH(mdh), idKhachHang(idKH), idDienThoai(idDT),
          soLuongMua(sl), tongTien(tong), trangThai(tt) {}

    int getMaDH() const { return maDH; }
    int getIdDT() const { return idDienThoai; }
    int getSoLuongMua() const { return soLuongMua; }
    double getTongTien() const { return tongTien; }
    string getTrangThai() const { return trangThai; }

    void setTrangThai(string tt) { trangThai = tt; }

    void xuat() const {
        cout << left << setw(8) << maDH
             << left << setw(10) << idKhachHang
             << left << setw(10) << idDienThoai
             << right << setw(8) << soLuongMua
             << right << setw(16) << fixed << setprecision(0) << tongTien
             << "   " << left << setw(16) << trangThai << "\n";
    }
};

// =========================================================================
// 4. LOP QUAN LY HE THONG (Con tro mang dong & Mang 2 chieu thong ke)
// =========================================================================
class QuanLyCuaHang {
private:
    DienThoai** dsDT; // Mang con tro doi tuong DienThoai
    int soDT;
    int capDT;

    Nguoi** dsNguoi;  // Mang con tro da hinh (KhachHang & NhanVien)
    int soNguoi;
    int capNguoi;

    DonHang** dsDH;   // Mang con tro doi tuong DonHang
    int soDH;
    int capDH;

    // Mang 2 chieu thong ke doanh thu: 4 Quy x 4 Hang (Apple, Samsung, Xiaomi, Oppo)
    double doanhThuQuyHang[4][4];

    void moRongDT() {
        capDT *= 2;
        DienThoai** moi = new DienThoai*[capDT];
        for (int i = 0; i < soDT; ++i) moi[i] = dsDT[i];
        delete[] dsDT;
        dsDT = moi;
    }

    void moRongNguoi() {
        capNguoi *= 2;
        Nguoi** moi = new Nguoi*[capNguoi];
        for (int i = 0; i < soNguoi; ++i) moi[i] = dsNguoi[i];
        delete[] dsNguoi;
        dsNguoi = moi;
    }

    void moRongDH() {
        capDH *= 2;
        DonHang** moi = new DonHang*[capDH];
        for (int i = 0; i < soDH; ++i) moi[i] = dsDH[i];
        delete[] dsDH;
        dsDH = moi;
    }

    int layChiSoHang(const string& hang) const {
        if (hang == "Apple") return 0;
        if (hang == "Samsung") return 1;
        if (hang == "Xiaomi") return 2;
        return 3; // Oppo / Hang khac
    }

public:
    QuanLyCuaHang() {
        capDT = 20; soDT = 0; dsDT = new DienThoai*[capDT];
        capNguoi = 20; soNguoi = 0; dsNguoi = new Nguoi*[capNguoi];
        capDH = 20; soDH = 0; dsDH = new DonHang*[capDH];

        for (int q = 0; q < 4; ++q)
            for (int h = 0; h < 4; ++h)
                doanhThuQuyHang[q][h] = 0;
    }

    ~QuanLyCuaHang() {
        for (int i = 0; i < soDT; ++i) delete dsDT[i];
        delete[] dsDT;

        for (int i = 0; i < soNguoi; ++i) delete dsNguoi[i];
        delete[] dsNguoi;

        for (int i = 0; i < soDH; ++i) delete dsDH[i];
        delete[] dsDH;
    }

    void khoiTaoDuLieuMau() {
        dsDT[soDT++] = new DienThoai(1, "iPhone 15 Pro Max", "Apple", 29990000, 10);
        dsDT[soDT++] = new DienThoai(2, "Galaxy S24 Ultra", "Samsung", 26500000, 8);
        dsDT[soDT++] = new DienThoai(3, "Xiaomi 14 Ultra", "Xiaomi", 22990000, 12);
        dsDT[soDT++] = new DienThoai(4, "Oppo Find X7", "Oppo", 19500000, 6);

        dsNguoi[soNguoi++] = new KhachHang(101, "Nguyen Van An", "0905111222", "Lien Chieu, Da Nang", 10);
        dsNguoi[soNguoi++] = new NhanVien(201, "Tran Thi Binh", "0914333444", "Quan ly don hang", 9500000);
    }

    // ---------- CUM 1: THEM - XOA - SUA DIEN THOAI ----------
    void xemDanhSachDT() const {
        cout << "\n--- DANH SACH DIEN THOAI ---\n";
        cout << left << setw(6) << "ID" << left << setw(22) << "Ten Dien Thoai"
             << left << setw(12) << "Hang" << right << setw(16) << "Gia (VND)"
             << right << setw(10) << "Ton Kho\n";
        cout << string(66, '-') << "\n";
        for (int i = 0; i < soDT; ++i) dsDT[i]->xuat();
    }

    void themDT() {
        if (soDT == capDT) moRongDT();
        DienThoai* dt = new DienThoai();
        dt->nhap();
        dsDT[soDT++] = dt;
        cout << "=> Them dien thoai thanh cong!\n";
    }

    void suaDT() {
        int id;
        cout << "Nhap ID dien thoai can sua: ";
        cin >> id;
        for (int i = 0; i < soDT; ++i) {
            if (dsDT[i]->getId() == id) {
                dsDT[i]->sua();
                cout << "=> Cap nhat dien thoai thanh cong!\n";
                return;
            }
        }
        cout << "=> Khong tim thay ID dien thoai!\n";
    }

    void xoaDT() {
        int id;
        cout << "Nhap ID dien thoai can xoa: ";
        cin >> id;
        for (int i = 0; i < soDT; ++i) {
            if (dsDT[i]->getId() == id) {
                delete dsDT[i];
                for (int j = i; j < soDT - 1; ++j) dsDT[j] = dsDT[j + 1];
                soDT--;
                cout << "=> Xoa dien thoai thanh cong!\n";
                return;
            }
        }
        cout << "=> Khong tim thay ID dien thoai!\n";
    }

    void sapXepDTTheoGia() {
        for (int i = 0; i < soDT - 1; ++i) {
            for (int j = i + 1; j < soDT; ++j) {
                if (dsDT[i]->getGia() > dsDT[j]->getGia()) {
                    DienThoai* tmp = dsDT[i];
                    dsDT[i] = dsDT[j];
                    dsDT[j] = tmp;
                }
            }
        }
        cout << "=> Da sap xep theo gia tang dan!\n";
        xemDanhSachDT();
    }

    // ---------- CUM 2: THEM - XOA - SUA KHACH HANG / NHAN VIEN ----------
    void xemDanhSachNguoi() const {
        cout << "\n--- DANH SACH KHACH HANG & NHAN VIEN (DA HINH) ---\n";
        for (int i = 0; i < soNguoi; ++i) {
            dsNguoi[i]->xuat(); // Goi ham ao virtual xuat()
        }
    }

    void themKhachHang() {
        if (soNguoi == capNguoi) moRongNguoi();
        Nguoi* kh = new KhachHang();
        kh->nhap();
        dsNguoi[soNguoi++] = kh;
        cout << "=> Them khach hang thanh cong!\n";
    }

    void suaKhachHang() {
        int id;
        cout << "Nhap ID khach hang can sua: ";
        cin >> id;
        for (int i = 0; i < soNguoi; ++i) {
            if (dsNguoi[i]->getId() == id && dsNguoi[i]->getLoai() == 1) {
                KhachHang* kh = dynamic_cast<KhachHang*>(dsNguoi[i]);
                if (kh) kh->suaThongTin();
                cout << "=> Cap nhat khach hang thanh cong!\n";
                return;
            }
        }
        cout << "=> Khong tim thay ID khach hang!\n";
    }

    void xoaNguoi() {
        int id;
        cout << "Nhap ID khach hang/nhan vien can xoa: ";
        cin >> id;
        for (int i = 0; i < soNguoi; ++i) {
            if (dsNguoi[i]->getId() == id) {
                delete dsNguoi[i];
                for (int j = i; j < soNguoi - 1; ++j) dsNguoi[j] = dsNguoi[j + 1];
                soNguoi--;
                cout << "=> Xoa thanh cong!\n";
                return;
            }
        }
        cout << "=> Khong tim thay ID!\n";
    }

    // ---------- CUM 3: THEM - XOA - SUA DON HANG TRUC TUYEN ----------
    void taoDonHang() {
        int maDH, idKH, idDT, slMua, quy;
        cout << "Nhap ma don hang: "; cin >> maDH;
        cout << "Nhap ID khach hang: "; cin >> idKH;
        cout << "Nhap ID dien thoai dat mua: "; cin >> idDT;
        cout << "Nhap quy dat hang (1-4): "; cin >> quy;

        DienThoai* dtChon = nullptr;
        for (int i = 0; i < soDT; ++i) {
            if (dsDT[i]->getId() == idDT) {
                dtChon = dsDT[i];
                break;
            }
        }
        if (!dtChon) {
            cout << "=> Khong tim thay ID dien thoai!\n";
            return;
        }

        cout << "Nhap so luong mua (Ton kho: " << dtChon->getSoLuong() << "): ";
        cin >> slMua;
        if (slMua <= 0 || slMua > dtChon->getSoLuong()) {
            cout << "=> So luong khong hop le!\n";
            return;
        }

        dtChon->setSoLuong(dtChon->getSoLuong() - slMua);
        double tong = slMua * dtChon->getGia();

        if (soDH == capDH) moRongDH();
        dsDH[soDH++] = new DonHang(maDH, idKH, idDT, slMua, tong);

        if (quy >= 1 && quy <= 4) {
            doanhThuQuyHang[quy - 1][layChiSoHang(dtChon->getHang())] += tong;
        }
        cout << "=> Dat hang thanh cong! Tong hoa don: " << fixed << setprecision(0) << tong << " VND\n";
    }

    void xemDanhSachDH() const {
        cout << "\n--- DANH SACH DON HANG TRUC TUYEN ---\n";
        cout << left << setw(8) << "MaDH" << left << setw(10) << "ID_KH"
             << left << setw(10) << "ID_DT" << right << setw(8) << "SL"
             << right << setw(16) << "Tong Tien" << "   " << left << setw(16) << "Trang Thai\n";
        cout << string(68, '-') << "\n";
        for (int i = 0; i < soDH; ++i) dsDH[i]->xuat();
    }

    void suaTrangThaiDH() {
        int maDH, chon;
        cout << "Nhap ma don hang can cap nhat: ";
        cin >> maDH;
        for (int i = 0; i < soDH; ++i) {
            if (dsDH[i]->getMaDH() == maDH) {
                cout << "1. Dang giao | 2. Hoan thanh | 3. Da huy -> Chon: ";
                cin >> chon;
                if (chon == 1) dsDH[i]->setTrangThai("Dang giao");
                else if (chon == 2) dsDH[i]->setTrangThai("Hoan thanh");
                else if (chon == 3) dsDH[i]->setTrangThai("Da huy");
                cout << "=> Cap nhat trang thai thanh cong!\n";
                return;
            }
        }
        cout << "=> Khong tim thay ma don hang!\n";
    }

    void xoaDonHang() {
        int maDH;
        cout << "Nhap ma don hang can xoa: ";
        cin >> maDH;
        for (int i = 0; i < soDH; ++i) {
            if (dsDH[i]->getMaDH() == maDH) {
                // Hoan lai ton kho truoc khi xoa don
                for (int k = 0; k < soDT; ++k) {
                    if (dsDT[k]->getId() == dsDH[i]->getIdDT()) {
                        dsDT[k]->setSoLuong(dsDT[k]->getSoLuong() + dsDH[i]->getSoLuongMua());
                        break;
                    }
                }
                delete dsDH[i];
                for (int j = i; j < soDH - 1; ++j) dsDH[j] = dsDH[j + 1];
                soDH--;
                cout << "=> Da xoa don hang va hoan lai ton kho!\n";
                return;
            }
        }
        cout << "=> Khong tim thay ma don hang!\n";
    }

    void thongKeMang2Chieu() const {
        string tenHang[4] = {"Apple", "Samsung", "Xiaomi", "Oppo/Khac"};
        cout << "\n--- BANG THONG KE DOANH THU THEO QUY & HANG (MANG 2 CHIEU) ---\n";
        cout << left << setw(10) << "Quy\\Hang";
        for (int h = 0; h < 4; ++h) cout << right << setw(15) << tenHang[h];
        cout << "\n" << string(70, '-') << "\n";

        for (int q = 0; q < 4; ++q) {
            cout << left << setw(10) << ("Quy " + to_string(q + 1));
            for (int h = 0; h < 4; ++h) {
                cout << right << setw(15) << fixed << setprecision(0) << doanhThuQuyHang[q][h];
            }
            cout << "\n";
        }
    }

    // ---------- DOC / GHI FILE DU LIEU ----------
    void luuTatCaFile() const {
        ofstream fDT("dienthoai.txt");
        if (fDT) {
            fDT << soDT << "\n";
            for (int i = 0; i < soDT; ++i) {
                fDT << dsDT[i]->getId() << "\n" << dsDT[i]->getTen() << "\n"
                    << dsDT[i]->getHang() << "\n" << fixed << setprecision(0)
                    << dsDT[i]->getGia() << "\n" << dsDT[i]->getSoLuong() << "\n";
            }
            fDT.close();
        }

        ofstream fNguoi("nguoi.txt");
        if (fNguoi) {
            fNguoi << soNguoi << "\n";
            for (int i = 0; i < soNguoi; ++i) dsNguoi[i]->ghiFile(fNguoi);
            fNguoi.close();
        }

        ofstream fDH("donhang.txt");
        if (fDH) {
            fDH << soDH << "\n";
            for (int i = 0; i < soDH; ++i) {
                fDH << dsDH[i]->getMaDH() << "\n" << dsDH[i]->getSoLuongMua() << "\n"
                    << fixed << setprecision(0) << dsDH[i]->getTongTien() << "\n"
                    << dsDH[i]->getTrangThai() << "\n";
            }
            fDH.close();
        }
        cout << "=> Da luu du lieu ra file dienthoai.txt, nguoi.txt, donhang.txt!\n";
    }

    void docDuLieuDT() {
        ifstream fDT("dienthoai.txt");
        if (!fDT) {
            khoiTaoDuLieuMau();
            return;
        }
        int n;
        if (!(fDT >> n) || n <= 0) {
            khoiTaoDuLieuMau();
            return;
        }
        for (int i = 0; i < n; ++i) {
            int id, sl;
            double gia;
            string ten, hang;
            fDT >> id; fDT.ignore();
            getline(fDT, ten);
            getline(fDT, hang);
            fDT >> gia >> sl;
            if (soDT == capDT) moRongDT();
            dsDT[soDT++] = new DienThoai(id, ten, hang, gia, sl);
        }
        fDT.close();
    }
};

// =========================================================================
// 5. HAM MAIN DIEU KHIEN MENU
// =========================================================================
int main() {
    QuanLyCuaHang ql;
    ql.docDuLieuDT();
    int chon;

    do {
        cout << "\n==========================================================\n";
        cout << "     HE THONG QUAN LY BAN HANG DIEN THOAI TRUC TUYEN      \n";
        cout << "==========================================================\n";
        cout << "1. Xem danh sach dien thoai     | 6. Them khach hang moi\n";
        cout << "2. Them dien thoai moi          | 7. Sua thong tin khach hang\n";
        cout << "3. Sua thong tin dien thoai     | 8. Xoa khach hang/nhan vien\n";
        cout << "4. Xoa dien thoai               | 9. Tao don hang truc tuyen\n";
        cout << "5. Sap xep dien thoai theo gia  | 10. Xem danh sach don hang\n";
        cout << "11. Sua trang thai don hang     | 12. Xoa don hang (hoan kho)\n";
        cout << "13. Xem DS Nguoi (Da hinh)      | 14. Thong ke doanh thu (2D)\n";
        cout << "15. Luu tat ca du lieu ra file  | 0. Thoat chuong trinh\n";
        cout << "==========================================================\n";
        cout << "Nhap lua chon cua ban: ";
        cin >> chon;

        switch (chon) {
            case 1: ql.xemDanhSachDT(); break;
            case 2: ql.themDT(); break;
            case 3: ql.suaDT(); break;
            case 4: ql.xoaDT(); break;
            case 5: ql.sapXepDTTheoGia(); break;
            case 6: ql.themKhachHang(); break;
            case 7: ql.suaKhachHang(); break;
            case 8: ql.xoaNguoi(); break;
            case 9: ql.taoDonHang(); break;
            case 10: ql.xemDanhSachDH(); break;
            case 11: ql.suaTrangThaiDH(); break;
            case 12: ql.xoaDonHang(); break;
            case 13: ql.xemDanhSachNguoi(); break;
            case 14: ql.thongKeMang2Chieu(); break;
            case 15: ql.luuTatCaFile(); break;
            case 0:
                ql.luuTatCaFile();
                cout << "Da luu va thoat chuong trinh!\n";
                break;
            default:
                cout << "Lua chon khong hop le!\n";
        }
    } while (chon != 0);

    return 0;
}
