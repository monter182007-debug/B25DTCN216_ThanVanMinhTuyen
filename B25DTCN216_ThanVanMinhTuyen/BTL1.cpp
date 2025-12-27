#include <iostream>
#include <string>
#include <vector> // Thu vien dung de quan ly danh sach dong (mang dong)

using namespace std;
// PHAN 1: DINH NGHIA DU LIEU (MODEL)
// A. CLASS LOP HOC=
class LopHoc {
private: 
    // Thuoc tinh rieng tu 
    // Chi co the truy cap tu ben trong class nay
    string maLop;
    string tenLop;
    string chuyenNganh;
    string phanLoai; 

public:
    // Ham khoi tao mac dinh
    LopHoc() {}
    
    // Ham khoi tao co tham so (tao nhanh doi tuong)
    LopHoc(string ma, string ten, string cn, string loai) {
        maLop = ma; tenLop = ten; chuyenNganh = cn; phanLoai = loai;
    }

    // --- GETTER (Lay du lieu ra) ---
    string getMaLop() { return maLop; }
    string getTenLop() { return tenLop; }
    
    // --- SETTER (Sua doi du lieu an toan) ---
    void setTenLop(string ten) { tenLop = ten; }

    // Ham hien thi thong tin ra man hinh
    void hienThiThongTin() {
        cout << "[" << maLop << "] " << tenLop << " - " << chuyenNganh << " (" << phanLoai << ")" << endl;
    }
};

// B. CLASS SINH VIEN
class SinhVien {
private:
    // Thuoc tinh private
    string maSV;
    string tenSV;
    string ngaySinh;
    string email;
    string sdt;

public:
    // Ham khoi tao
    SinhVien() {}
    SinhVien(string ma, string ten, string ns, string mail, string dt) {
        maSV = ma; tenSV = ten; ngaySinh = ns; email = mail; sdt = dt;
    }

    // Getter
    string getMaSV() { return maSV; }
    string getTenSV() { return tenSV; }

    // Setter (vi du cho phep sua ten)
    void setTenSV(string ten) { tenSV = ten; }

    void hienThiThongTin() {
        cout << "[" << maSV << "] " << tenSV << " - " << ngaySinh << " - " << email << " - " << sdt << endl;
    }
};

// PHAN 2: DA HINH & KE THUA (QUAN LY)

// LOP CHA (Interface) - Quy dinh cac chuc nang bat buoc
class QuanLyChung {
public:
    // Cac ham ao thuan tuy (virtual ... = 0)
    // Day la hop dong: Ai ke thua lop nay bat buoc phai code lai cac ham nay
    virtual void hienThi() = 0;
    virtual void them() = 0;
    virtual void sua() = 0;
    virtual void xoa() = 0;
};

// --- QUAN LY LOP HOC (Ke thua QuanLyChung) ---
class QuanLyLopHoc : public QuanLyChung {
private:
    vector<LopHoc> danhSachLop; // Danh sach luu tru cac doi tuong LopHoc

public:
    // 1. Chuc nang Them moi
    void them() {
        string ma, ten, cn, loai;
        cin.ignore(); // Xoa bo nho dem de tranh troi lenh
        cout << "Nhap ma lop: "; getline(cin, ma);
        
        // Kiem tra trung ma (Logic nang cao)
        for(LopHoc &l : danhSachLop) {
            if(l.getMaLop() == ma) {
                cout << "Loi: Ma lop da ton tai!\n"; return;
            }
        }
        
        cout << "Nhap ten lop: "; getline(cin, ten);
        cout << "Chuyen nganh: "; getline(cin, cn);
        cout << "Phan loai (CNTT/Ngoai ngu): "; getline(cin, loai);

        // Tao doi tuong va them vao danh sach
        LopHoc l(ma, ten, cn, loai);
        danhSachLop.push_back(l);
        cout << "-> Them lop thanh cong!" << endl;
    }

    // 2. Chuc nang Hien thi
    void hienThi() {
        cout << "\n--- DANH SACH LOP HOC ---" << endl;
        if (danhSachLop.empty()) cout << "Danh sach trong!" << endl;
        
        // Duyet qua tung phan tu trong vector
        for (int i = 0; i < danhSachLop.size(); i++) {
            danhSachLop[i].hienThiThongTin();
        }
    }

    // 3. Chuc nang Xoa
    void xoa() {
        string ma;
        cout << "Nhap ma lop can xoa: "; cin >> ma;
        for (int i = 0; i < danhSachLop.size(); i++) {
            // Su dung Getter de so sanh ma
            if (danhSachLop[i].getMaLop() == ma) { 
                danhSachLop.erase(danhSachLop.begin() + i); // Xoa phan tu thu i
                cout << "-> Xoa thanh cong!" << endl;
                return;
            }
        }
        cout << "-> Khong tim thay ma lop nay!" << endl;
    }

    // 4. Chuc nang Sua (Cap nhat)
    void sua() {
        string ma;
        cout << "Nhap ma lop can sua: "; cin >> ma;
        for (int i = 0; i < danhSachLop.size(); i++) {
            if (danhSachLop[i].getMaLop() == ma) {
                cin.ignore();
                string tenMoi;
                cout << "Nhap ten lop moi: "; 
                getline(cin, tenMoi);
                
                // Su dung Setter de cap nhat du lieu
                danhSachLop[i].setTenLop(tenMoi); 
                cout << "-> Cap nhat xong!" << endl;
                return;
            }
        }
        cout << "-> Khong tim thay!" << endl;
    }
};

// --- QUAN LY SINH VIEN (Ke thua QuanLyChung) ---
class QuanLySinhVien : public QuanLyChung {
private:
    vector<SinhVien> danhSachSV; // Danh sach luu SinhVien

public:
    // Logic tuong tu nhu QuanLyLopHoc nhung ap dung cho Sinh Vien
    void them() {
        string ma, ten, ns, mail, dt;
        cin.ignore();
        cout << "Nhap ma SV: "; getline(cin, ma);
        
        // Check trung ma SV
        for(SinhVien &s : danhSachSV) {
            if(s.getMaSV() == ma) {
                cout << "Loi: Ma SV da ton tai!\n"; return;
            }
        }
        
        cout << "Nhap ten SV: "; getline(cin, ten);
        cout << "Ngay sinh: "; getline(cin, ns);
        cout << "Email: "; getline(cin, mail);
        cout << "SDT: "; getline(cin, dt);

        SinhVien sv(ma, ten, ns, mail, dt);
        danhSachSV.push_back(sv);
        cout << "-> Them SV thanh cong!" << endl;
    }

    void hienThi() {
        cout << "\n--- DANH SACH SINH VIEN ---" << endl;
        if (danhSachSV.empty()) cout << "Danh sach trong!" << endl;
        for (int i = 0; i < danhSachSV.size(); i++) {
            danhSachSV[i].hienThiThongTin();
        }
    }

    void xoa() {
        string ma;
        cout << "Nhap ma SV can xoa: "; cin >> ma;
        for (int i = 0; i < danhSachSV.size(); i++) {
            if (danhSachSV[i].getMaSV() == ma) {
                danhSachSV.erase(danhSachSV.begin() + i);
                cout << "-> Xoa thanh cong!" << endl;
                return;
            }
        }
        cout << "-> Khong tim thay ma SV nay!" << endl;
    }

    void sua() {
        string ma;
        cout << "Nhap ma SV can sua: "; cin >> ma;
        for (int i = 0; i < danhSachSV.size(); i++) {
            if (danhSachSV[i].getMaSV() == ma) {
                cin.ignore();
                string tenMoi;
                cout << "Nhap ten SV moi: "; 
                getline(cin, tenMoi);
                danhSachSV[i].setTenSV(tenMoi);
                cout << "-> Cap nhat xong!" << endl;
                return;
            }
        }
        cout << "-> Khong tim thay!" << endl;
    }
};

// PHAN 3: HAM MAIN & MENU

// Ham Menu Con su dung ky thuat DA HINH
// Nhan tham so la con tro QuanLyChung -> co the truyen vao ca QL Lop va QL SV
void chayMenuCon(QuanLyChung* ql) {
    int chon;
    do {
        cout << "\n--- CHUC NANG ---" << endl;
        cout << "1. Hien thi danh sach" << endl;
        cout << "2. Them moi" << endl;
        cout << "3. Xoa" << endl;
        cout << "4. Cap nhat thong tin" << endl;
        cout << "0. Quay lai menu chinh" << endl;
        cout << "Lua chon cua ban: "; cin >> chon;

        // Goi cac ham ao da duoc ghi de
        switch(chon) {
            case 1: ql->hienThi(); break;
            case 2: ql->them(); break;
            case 3: ql->xoa(); break;
            case 4: ql->sua(); break;
            case 0: break;
            default: cout << "Nhap sai, vui long nhap lai!" << endl;
        }
    } while (chon != 0);
}

int main() {
    // Tao 2 doi tuong quan ly rieng biet
    QuanLyLopHoc qlLop;
    QuanLySinhVien qlSV;
    
    int chon;
    while(true) {
        cout << "\n=== HE THONG QUAN LY RIKKEI EDU ===" << endl;
        cout << "1. Quan ly LOP HOC" << endl;
        cout << "2. Quan ly SINH VIEN" << endl;
        cout << "0. Thoat chuong trinh" << endl;
        cout << "Moi chon chuc nang: "; 
        cin >> chon;

        if (chon == 1) {
            // Truyen dia chi cua doi tuong Lop Hoc vao ham Menu Con
            chayMenuCon(&qlLop);
        } else if (chon == 2) {
            // Truyen dia chi cua doi tuong Sinh Vien vao ham Menu Con
            chayMenuCon(&qlSV);
        } else if (chon == 0) {
            cout << "Tam biet!";
            break;
        } else {
            cout << "Lua chon khong hop le!" << endl;
        }
    }
    return 0;
}
