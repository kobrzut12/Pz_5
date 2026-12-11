#include <chrono>
#include <exception>
#include <iomanip>
#include <iostream>
#include <thread>
#include <vector>

using namespace std;

int main() {
    long long n;
    int liczbaWatkow;

    cout << "Podaj liczbe podprzedzialow i liczbe watkow: ";
    if (!(cin >> n >> liczbaWatkow) || n <= 0 || liczbaWatkow <= 0) {
        cerr << "Podaj dwie dodatnie liczby calkowite.\n";
        return 1;
    }

    auto start = chrono::steady_clock::now();
    double dx = 1.0 / n;
    long long naWatek = n / liczbaWatkow;
    long long reszta = n % liczbaWatkow;
    long long poczatek = 0;
    vector<double> sumy;
    vector<thread> watki;

    try {
        sumy.resize(liczbaWatkow);
        for (int t = 0; t < liczbaWatkow; ++t) {
            long long koniec = poczatek + naWatek;
            if (t < reszta) {
                ++koniec;
            }

            watki.emplace_back([poczatek, koniec, dx, t, &sumy] {
                double suma = 0.0;
                for (long long i = poczatek; i < koniec; ++i) {
                    double x = (i + 0.5) * dx;
                    suma += 4.0 / (1.0 + x * x);
                }
                sumy[t] = suma;
            });

            poczatek = koniec;
        }
    } catch (const exception& blad) {
        cerr << "Blad uruchamiania watkow: " << blad.what() << '\n';
    }

    for (thread& watek : watki) {
        watek.join();
    }
    if (watki.size() != static_cast<size_t>(liczbaWatkow)) {
        return 1;
    }

    double suma = 0.0;
    for (double czesc : sumy) {
        suma += czesc;
    }

    double pi = suma * dx;
    chrono::duration<double> czas = chrono::steady_clock::now() - start;

    cout << fixed << setprecision(15) << "Pi: " << pi << '\n';
    cout << setprecision(9) << "Czas [s]: " << czas.count() << '\n';
}