#include "SnakeCore.h"
#include <iostream>
#include <conio.h> // Thu vien nay co ham _kbhit() va _getch() de bat phim
#include <ctime>   // De random so khac nhau moi lan choi

using namespace std;

// Khoi tao game, lay quyen dieu khien console
GameSnake::GameSnake(int w, int h) : chieuRong(w), chieuCao(h) {
    consoleHandle = GetStdHandle(STD_OUTPUT_HANDLE); // Lay tay cam console
    AnConTroChuot(); // Tat cai dau gach nhap nhay di cho dep
    CaiDatBanDau();
}

void GameSnake::CaiDatBanDau() {
    ketThucGame = false;
    huongHienTai = DUNG_YEN;
    diemSo = 0;

    // Cho con ran xuat hien o giua ban do
    dauRan.x = chieuRong / 2;
    dauRan.y = chieuCao / 2;

    // Xoa sach than ran cu neu choi lai tu dau
    thanRan.clear();

    TaoQuaTaoMoi();
}

void GameSnake::TaoQuaTaoMoi() {
    // Random vi tri tao. 
    // Tru di 2 de tao khong bi roi vao tuong bao
    quaTao.x = rand() % (chieuRong - 2) + 1;
    quaTao.y = rand() % (chieuCao - 2) + 1;
}

// Day la bi quyet de game nhin nhu chuyen nghiep: An con tro di
void GameSnake::AnConTroChuot() {
    CONSOLE_CURSOR_INFO thongTinConTro;
    GetConsoleCursorInfo(consoleHandle, &thongTinConTro);
    thongTinConTro.bVisible = false; // Set cai nay thanh false la mat hinh
    SetConsoleCursorInfo(consoleHandle, &thongTinConTro);
}

// Ham than thanh giup chong giat man hinh (Anti-Flicker)
void GameSnake::DiChuyenConTro(int x, int y) {
    COORD toaDo;
    toaDo.X = x;
    toaDo.Y = y;
    SetConsoleCursorPosition(consoleHandle, toaDo);
}

void GameSnake::VeManHinh() {
    // Thay vi xoa man hinh bang cls, minh dua con tro ve goc (0,0) roi ve de len
    DiChuyenConTro(0, 0);

    // Ve canh tren cung
    for (int i = 0; i < chieuRong; i++) cout << "#";
    cout << endl;

    // Ve than ban do
    for (int i = 0; i < chieuCao; i++) {
        for (int j = 0; j < chieuRong; j++) {
            if (j == 0) cout << "#"; // Tuong trai
            else if (j == chieuRong - 1) cout << "#"; // Tuong phai
            else if (i == dauRan.y && j == dauRan.x) cout << "O"; // Dau ran
            else if (i == quaTao.y && j == quaTao.x) cout << "P"; // Qua tao (P for Power/Point)
            else {
                // Doan nay hoi phuc tap xiu: phai check xem cho nay co phai la than ran khong
                bool laThanRan = false;
                for (auto& dot : thanRan) {
                    if (dot.x == j && dot.y == i) {
                        cout << "o"; // Ve dot than
                        laThanRan = true;
                        break;
                    }
                }
                // Neu khong phai ran, khong phai tao, thi in khoang trang
                if (!laThanRan) cout << " ";
            }
        }
        cout << endl;
    }

    // Ve canh duoi cung
    for (int i = 0; i < chieuRong; i++) cout << "#";
    cout << endl;

    cout << "Diem so: " << diemSo << "   " << endl;
    cout << "Dung phim W, A, S, D de dieu khien. X de thoat." << endl;
}

void GameSnake::XuLyNhapLieu() {
    // _kbhit() kiem tra xem co phim nao dang duoc nhan khong
    if (_kbhit()) {
        // _getch() lay phim do ngay lap tuc ma khong can nhan Enter
        switch (_getch()) {
        case 'a':
            // Dang di phai thi khong duoc queo trai ngay (tu can minh)
            if (huongHienTai != PHAI) huongHienTai = TRAI;
            break;
        case 'd':
            if (huongHienTai != TRAI) huongHienTai = PHAI;
            break;
        case 'w':
            if (huongHienTai != XUONG) huongHienTai = LEN;
            break;
        case 's':
            if (huongHienTai != LEN) huongHienTai = XUONG;
            break;
        case 'x':
            ketThucGame = true;
            break;
        }
    }
}

void GameSnake::XuLyLogic() {
    if (huongHienTai == DUNG_YEN) return;

    // 1. Luu lai vi tri cai dau hien tai, de lat nua bien no thanh dot than dau tien
    ToaDo viTriCu = dauRan;

    // 2. Di chuyen phan than
    // Logic o day la: Them cai dau cu vao dau danh sach than, va cat bo cai duoi cung
    if (!thanRan.empty()) {
        thanRan.insert(thanRan.begin(), viTriCu);
        thanRan.pop_back(); // Xoa dot cuoi cung (tao cam giac ran truon di)
    }

    // 3. Di chuyen cai dau theo huong moi
    switch (huongHienTai) {
    case TRAI:  dauRan.x--; break;
    case PHAI: dauRan.x++; break;
    case LEN:    dauRan.y--; break;
    case XUONG:  dauRan.y++; break;
    }

    // 4. Kiem tra va cham tuong
    // Neu dau cham vao tuong trai (0) hoac phai (rong-1)...
    if (dauRan.x <= 0 || dauRan.x >= chieuRong - 1 ||dauRan.y < 0 || dauRan.y >= chieuCao) {
        ketThucGame = true;
    }

    // 5. Kiem tra va cham chinh minh (Can vao duoi)
    for (auto& dot : thanRan) {
        if (dot.x == dauRan.x && dot.y == dauRan.y) {
            ketThucGame = true;
        }
    }

    // 6. An tao
    if (dauRan.x == quaTao.x && dauRan.y == quaTao.y) {
        diemSo += 10;
        TaoQuaTaoMoi();
        // Khi an tao, than ran dai ra.
        // Logic don gian nhat la nhet them mot dot vao than.
        // O buoc 2 minh da xoa duoi, gio an duoc tao thi minh nhet lai cai vi tri vua xoa (hoac don gian la push_back viTriCu)
        thanRan.push_back(viTriCu);
    }
}