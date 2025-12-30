#pragma once
#pragma once // Cai nay giup tranh loi include file nhieu lan
#include <vector>
#include <windows.h> // Thu vien quan trong de xu ly do hoa console

// Dinh nghia cac huong di chuyen. Dung enum cho no chuyen nghiep,
// chu dung so 1,2,3,4 nhin code roi mat lam.
enum HuongDi { DUNG_YEN = 0, TRAI, PHAI, LEN, XUONG };

// Cau truc toa do mot diem tren man hinh (X, Y)
struct ToaDo {
    int x;
    int y;
};

class GameSnake {
private:
    bool ketThucGame;

    // Kich thuoc man hinh console ma minh muon ve
    const int chieuRong;
    const int chieuCao;

    // Diem so nguoi choi
    int diemSo;

    // Trang thai cua con ran
    HuongDi huongHienTai;
    ToaDo dauRan;
    std::vector<ToaDo> thanRan; // Dung vector de chua cai duoi, dai bao nhieu cung duoc

    // Toa do cua moi
    ToaDo quaTao;

    // Cai nay la "but ve" cua Windows, dung de dieu khien con tro
    HANDLE consoleHandle;

    // Ham phu tro (chi dung noi bo trong class nay thoi)
    void TaoQuaTaoMoi();
    void DiChuyenConTro(int x, int y);
    void AnConTroChuot();

public:
    // Ham khoi tao (Constructor)
    GameSnake(int w, int h);

    // Cac ham chinh dieu khien game
    void CaiDatBanDau();   // Setup
    void XuLyNhapLieu();   // Input
    void XuLyLogic();      // Logic
    void VeManHinh();      // Render

    // Ham de check xem game over chua
    bool KiemTraKetThuc() const { return ketThucGame; }
    int LayDiemSo() const { return diemSo; }
};