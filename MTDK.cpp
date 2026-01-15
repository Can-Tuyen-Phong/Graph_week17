#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>
#include <string>

using namespace std;

string tinhThanh[] = {
    "",
    "Ha Noi", "Hai Duong", "Hai Phong", "Uong Bi",
    "Bac Giang", "Bac Ninh", "Thai Nguyen",
    "Son Tay", "Hoa Binh", "Phu Ly", "Hung Yen"
};

const int SO_DINH = 11;
int maTranKe[SO_DINH + 1][SO_DINH + 1] = {0};
vector<int> danhSachKe[SO_DINH + 1];

void themCanh(int dinh1, int dinh2) {
    maTranKe[dinh1][dinh2] = 1;
    maTranKe[dinh2][dinh1] = 1;
    danhSachKe[dinh1].push_back(dinh2);
    danhSachKe[dinh2].push_back(dinh1);
}


void duyetRong(int dinhBatDau) {
    vector<bool> daTham(SO_DINH + 1, false);
    queue<int> hangDoi;
    daTham[dinhBatDau] = true;
    hangDoi.push(dinhBatDau);
    while (!hangDoi.empty()) {
        int dinhHienTai = hangDoi.front();
        hangDoi.pop();
        cout << tinhThanh[dinhHienTai] << " -> ";
        vector<int> dinhKe;
        for (int dinh = 1; dinh <= SO_DINH; dinh++) {
            if (maTranKe[dinhHienTai][dinh] == 1 && !daTham[dinh]) {
                dinhKe.push_back(dinh);
            }
        }
        sort(dinhKe.begin(), dinhKe.end(), greater<int>());

        for (int dinh : dinhKe) {
            if (!daTham[dinh]) {
                daTham[dinh] = true;
                hangDoi.push(dinh);
            }
        }
    }
}

int main() {
    themCanh(1, 2); themCanh(1, 6); themCanh(1, 7);
    themCanh(1, 8); themCanh(1, 9); themCanh(1, 10);
    themCanh(2, 3); themCanh(2, 11);
    themCanh(3, 4);
    themCanh(4, 5); themCanh(4, 6);
    themCanh(5, 6);
    themCanh(10, 11);
    for (int i = 1; i <= SO_DINH; i++) {
        for (int j = 1; j <= SO_DINH; j++)
            cout << maTranKe[i][j] << " ";
        cout << endl;
    }

    cout << endl;
    duyetRong(1);

    return 0;
}
