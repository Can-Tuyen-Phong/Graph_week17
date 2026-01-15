#include <iostream>
#include <queue>
#include <algorithm>

using namespace std;

struct Node {
    int dinh;
    Node* tiepTheo;
};

struct DoThi {
    int soDinh;
    Node** danhSachKe;
};

Node* taoNode(int dinh) {
    Node* nodeMoi = new Node;
    nodeMoi->dinh = dinh;
    nodeMoi->tiepTheo = nullptr;
    return nodeMoi;
}

DoThi* taoDoThi(int soDinh) {
    DoThi* doThi = new DoThi;
    doThi->soDinh = soDinh;
    doThi->danhSachKe = new Node*[soDinh + 1];

    for (int i = 0; i <= soDinh; i++)
        doThi->danhSachKe[i] = nullptr;

    return doThi;
}

void themCanh(DoThi* doThi, int dinh1, int dinh2) {
    Node* nodeMoi = taoNode(dinh2);
    nodeMoi->tiepTheo = doThi->danhSachKe[dinh1];
    doThi->danhSachKe[dinh1] = nodeMoi;

    nodeMoi = taoNode(dinh1);
    nodeMoi->tiepTheo = doThi->danhSachKe[dinh2];
    doThi->danhSachKe[dinh2] = nodeMoi;
}

void duyetRong(DoThi* doThi, int dinhBatDau) {
    bool* daTham = new bool[doThi->soDinh + 1]{false};
    queue<int> hangDoi;

    daTham[dinhBatDau] = true;
    hangDoi.push(dinhBatDau);

    while (!hangDoi.empty()) {
        int dinhHienTai = hangDoi.front();
        hangDoi.pop();

        cout << dinhHienTai << " ";

        int dsDinhKe[20];
        int soLuong = 0;

        Node* tam = doThi->danhSachKe[dinhHienTai];
        while (tam) {
            if (!daTham[tam->dinh]) {
                dsDinhKe[soLuong++] = tam->dinh;
            }
            tam = tam->tiepTheo;
        }

        sort(dsDinhKe, dsDinhKe + soLuong, greater<int>());

        for (int i = 0; i < soLuong; i++) {
            daTham[dsDinhKe[i]] = true;
            hangDoi.push(dsDinhKe[i]);
        }
    }

    cout << endl;
}

int main() {
    int soDinh = 11;
    DoThi* doThi = taoDoThi(soDinh);

    themCanh(doThi, 1, 2); themCanh(doThi, 1, 6); themCanh(doThi, 1, 7);
    themCanh(doThi, 1, 8); themCanh(doThi, 1, 9); themCanh(doThi, 1, 10);
    themCanh(doThi, 2, 3); themCanh(doThi, 2, 11);
    themCanh(doThi, 3, 4);
    themCanh(doThi, 4, 5); themCanh(doThi, 4, 6);
    themCanh(doThi, 5, 6);
    themCanh(doThi, 10, 11);

    for (int i = 1; i <= soDinh; i++) {
        Node* tam = doThi->danhSachKe[i];
        cout << "Dinh " << i << ": ";
        while (tam) {
            cout << tam->dinh << " -> ";
            tam = tam->tiepTheo;
        }
        cout << "NULL\n";
    }

    cout << "\nDuyet BFS: ";
    duyetRong(doThi, 1);

    return 0;
}
