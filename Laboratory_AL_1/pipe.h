#pragma once
#include <fstream>
#include <iostream>
#include <set>
#include <string>
#include <sstream>
#include <unordered_map>

// Общий файл логирования и функция ввода строки определены в main.cpp.
extern std::ofstream log_fayl;

// Шаблонная функция ввода числа в заданном диапазоне.
template <typename T>
T vvod_chisla(const T& min_znachenie, const T& max_znachenie) {
    T chislo;
    std::string stroka;

    while (true) {
        std::getline(std::cin >> std::ws, stroka);
        std::istringstream potok(stroka);

        if (potok >> chislo) {
            potok >> std::ws;

            if (potok.eof() &&
                chislo >= min_znachenie &&
                chislo <= max_znachenie) {
                break;
            }
        }
        std::cout << "Ошибка! Введите корректное число от "
            << min_znachenie << " до " << max_znachenie << ": ";
    }
    log_fayl << chislo << std::endl;
    return chislo;
}
std::string vvod_stroki();

// Класс трубы.
class Truba {
private:
    static int nextId;
    int id;
    std::string nazvanie;
    double dlina;
    int diametr;
    bool v_remonte;

public:
    Truba();
    Truba(const std::string& nazvanie, double dlina, int diametr);

    static void resetId() {
        nextId = 1;
    }
    int getId() const {
        return id;
    }
    const std::string& getNazvanie() const {
        return nazvanie;
    }
    double getDlina() const {
        return dlina;
    }
    int getDiametr() const {
        return diametr;
    }
    bool isInRepair() const {
        return v_remonte;
    }
    void setRepair(bool value) {
        v_remonte = value;
    }
    void save(std::ostream& fayl) const;
    bool load(std::istream& fayl);
};

// Функции работы с трубами.
void pokazat_trubu(int id, const Truba& truba);
void dobavit_trubu(std::unordered_map<int, Truba>& trubi);
void redaktirovat_trubu(std::unordered_map<int, Truba>& trubi);
void udalit_trubu(std::unordered_map<int, Truba>& trubi);

void paketnoe_redaktirovanie_trub(
    std::unordered_map<int, Truba>& trubi,
    const std::set<int>& naydennie_id);

void poisk_trub(std::unordered_map<int, Truba>& trubi);