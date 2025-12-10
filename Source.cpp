#include <iostream>
#include <cmath>
#include <stdexcept>
#include <string>

using namespace std;

struct Time {
    int h; 
    int m; 
    int s; 
};

class TimeErrorEmpty {};

class TimeErrorIndep {
public:
    int h, m, s;
    string message;
    TimeErrorIndep(int _h, int _m, int _s, string msg) : h(_h), m(_m), s(_s), message(msg) {}
};

class TimeErrorInherit : public logic_error {
public:
    int h, m, s;
    TimeErrorInherit(int _h, int _m, int _s, const string& msg) : logic_error(msg), h(_h), m(_m), s(_s) {}
};


long toSeconds(const Time& t) {
    return t.h * 3600 + t.m * 60 + t.s;
}

bool isValid(const Time& t) {
    return (t.h >= 0 && t.h <= 23) && (t.m >= 0 && t.m <= 59) && (t.s >= 0 && t.s <= 59);
}


int calcDuration_NoSpec(Time start, Time end) {
    if (!isValid(start) || !isValid(end)) {
        throw invalid_argument("Invalid time format (NoSpec)");
    }
    long startSec = toSeconds(start);
    long endSec = toSeconds(end);

    if (endSec < startSec) {
        throw invalid_argument("End time is before start time (NoSpec)");
    }

    long diff = endSec - startSec;
    return (int)ceil(diff / 60.0);
}

int calcDuration_NoThrow(Time start, Time end) throw() {
    if (!isValid(start) || !isValid(end)) {
        return -1;
    }
    long startSec = toSeconds(start);
    long endSec = toSeconds(end);

    if (endSec < startSec) {
        return -1;
    }

    long diff = endSec - startSec;
    return (int)ceil(diff / 60.0);
}

int calcDuration_StdSpec(Time start, Time end) throw(logic_error) {
    if (!isValid(start) || !isValid(end)) {
        throw logic_error("Invalid time format (StdSpec)");
    }
    long startSec = toSeconds(start);
    long endSec = toSeconds(end);

    if (endSec < startSec) {
        throw logic_error("End time is before start time (StdSpec)");
    }

    long diff = endSec - startSec;
    return (int)ceil(diff / 60.0);
}


int calcDuration_Custom(Time start, Time end, int exceptionType) {

    if (!isValid(start)) {
        if (exceptionType == 1) throw TimeErrorEmpty();
        if (exceptionType == 2) throw TimeErrorIndep(start.h, start.m, start.s, "Invalid Start Time");
        if (exceptionType == 3) throw TimeErrorInherit(start.h, start.m, start.s, "Invalid Start Time");
    }
    if (!isValid(end)) {
        if (exceptionType == 1) throw TimeErrorEmpty();
        if (exceptionType == 2) throw TimeErrorIndep(end.h, end.m, end.s, "Invalid End Time");
        if (exceptionType == 3) throw TimeErrorInherit(end.h, end.m, end.s, "Invalid End Time");
    }

    long startSec = toSeconds(start);
    long endSec = toSeconds(end);

    if (endSec < startSec) {
        if (exceptionType == 1) throw TimeErrorEmpty();
        if (exceptionType == 2) throw TimeErrorIndep(end.h, end.m, end.s, "End < Start");
        if (exceptionType == 3) throw TimeErrorInherit(end.h, end.m, end.s, "End < Start");
    }

    long diff = endSec - startSec;
    return (int)ceil(diff / 60.0);
}


int main() {
    setlocale(LC_ALL, "");

    Time t1, t2;

    cout << "Введiть час початку розмови (Години Хвилини Секунди) [приклад: 14 30 00]: ";
    cin >> t1.h >> t1.m >> t1.s;

    cout << "Введiть час закiнчення розмови (Години Хвилини Секунди) [приклад: 14 35 15]: ";
    cin >> t2.h >> t2.m >> t2.s;

    cout << "\n--- Тестування варiантiв функцiй ---\n" << endl;

    try {
        cout << "1. Функцiя без специфiкацiї: ";
        int minutes = calcDuration_NoSpec(t1, t2);
        cout << minutes << " хв." << endl;
    }
    catch (const invalid_argument& e) {
        cerr << "ПОМИЛКА (Standard): " << e.what() << endl;
    }

    cout << "2. Функцiя throw() (noexcept): ";
    int res = calcDuration_NoThrow(t1, t2);
    if (res == -1) cout << "ПОМИЛКА (Повернуто код помилки, щоб уникнути crash)" << endl;
    else cout << res << " хв." << endl;

    try {
        cout << "3. Функцiя throw(logic_error): ";
        int minutes = calcDuration_StdSpec(t1, t2);
        cout << minutes << " хв." << endl;
    }
    catch (const logic_error& e) {
        cerr << "ПОМИЛКА (Logic Error): " << e.what() << endl;
    }

    cout << "4. Функцiя з власними виключеннями:" << endl;

    try {
        cout << "   - Тип 1 (Порожнiй клас): ";
        calcDuration_Custom(t1, t2, 1);
        cout << "OK" << endl;
    }
    catch (const TimeErrorEmpty&) {
        cerr << "ПОМИЛКА: Перехоплено TimeErrorEmpty" << endl;
    }

    try {
        cout << "   - Тип 2 (Незалежний клас з полями): ";
        calcDuration_Custom(t1, t2, 2);
        cout << "OK" << endl;
    }
    catch (const TimeErrorIndep& e) {
        cerr << "ПОМИЛКА: " << e.message << " [Дані: " << e.h << ":" << e.m << ":" << e.s << "]" << endl;
    }

    try {
        cout << "   - Тип 3 (Спадкоємець std::exception): ";
        int m = calcDuration_Custom(t1, t2, 3);
        cout << m << " хв." << endl;
    }
    catch (const TimeErrorInherit& e) {
        cerr << "ПОМИЛКА: " << e.what() << " [Дані: " << e.h << ":" << e.m << ":" << e.s << "]" << endl;
    }

    return 0;
}