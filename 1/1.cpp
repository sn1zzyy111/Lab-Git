#include <iostream>
#include <fstream>
#include <iomanip>
using namespace std;

int main() {
    double a, b, h, x, y;
    int n;
    char save;

    cout << "Enter a: ";
    cin >> a;
    cout << "Enter b: ";
    cin >> b;
    cout << "Enter h: ";
    cin >> h;
    cout << "Enter n: ";
    cin >> n;

    if (a > b || h <= 0 || n <= 0) {
        cout << "Invalid input data!" << endl;
        return 1;
    }

    cout << "Save to file? (y/n): ";
    cin >> save;

    ofstream fout;

    if (save == 'y' || save == 'Y') {
        fout.open("results.txt");
        if (!fout) {
            cout << "File error!" << endl;
            return 1;
        }
    }

    cout << fixed << setprecision(4);

    for (int k = 0; ; k++) {
        x = a + k * h;

        if (x > b + 1e-9)
            break;

        if (x <= 0) {
            y = 1;

            for (int i = 0; i < n; i++) {
                y = y * (i + i);
            }
        }
        else {
            y = 0;

            for (int i = 0; i < n; i++) {
                for (int j = 0; j < n; j++) {
                    y = y + (x + j) / (i + j + 1);
                }
            }
        }

        cout << "x = " << x
            << "  y = " << y << endl;

        if (fout.is_open()) {
            fout << fixed << setprecision(4);
            fout << "x = " << x
                << "  y = " << y << endl;
        }
    }

    if (fout.is_open()) {
        fout.close();
        cout << "Results saved!" << endl;
    }

    return 0;
}
