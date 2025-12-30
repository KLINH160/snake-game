#include <iostream>
#include <windows.h>
#include "SnakeCore.h"

using namespace std;

int main() {
    // Khoi tao bo sinh so ngau nhien theo thoi gian thuc
    // Neu khong co dong nay, moi lan choi qua tao se xuat hien y chang nhau
    srand(static_cast<unsigned int>(time(0)));

    // Tao game voi kich thuoc map la 25x25
    GameSnake game(25, 25);

    // Vong lap game (Game Loop) - Trai tim cua tro choi
    while (!game.KiemTraKetThuc()) {
        game.VeManHinh();
        game.XuLyNhapLieu();
        game.XuLyLogic();

        // Dieu chinh toc do game.
        // Sleep(100) nghia la nghi 100 miligiay (0.1 giay) giua cac khung hinh.
        // Muon kho hon thi giam so nay xuong (vid du 50).
        Sleep(100);
    }

    // Man hinh ket thuc
    cout << "\n=== GAME OVER ===" << endl;
    cout << "Tong diem cua ban: " << game.LayDiemSo() << endl;

    // Dung man hinh lai de nguoi choi kip nhin diem so
    system("pause");
    return 0;
}