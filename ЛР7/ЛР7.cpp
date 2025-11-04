/*Варіант 3: Створити базовий клас ПРОГРЕСІЯ з одним дійсним полем даних - перший член прогресії. Створити похідні класи: АРИФМЕТИЧНА
ПРОГРЕСІЯ і ГЕОМЕТРИЧНА ПРОГРЕСІЯ. Кожен клас має додткове поле типу double - постійна різниця для арифметичної і постійне
відношення для геометричної прогресії. Визначити функції обчислення суми та n-го елемента.*/

#include <iostream>
#include <iomanip>
#include <string>
#include <vector>
#include <memory>
#include <stdexcept>
#include <limits>
#include <cmath>
#include <locale>
#include <cstddef>

#ifdef _WIN32
#define NOMINMAX
#include <io.h>
#include <fcntl.h>
#include <windows.h>
#endif

static inline bool is_finite(double x) { return std::isfinite(x); }
static inline double dabs(double x) { return std::fabs(x); }
static inline double dmax(double a, double b) { return a > b ? a : b; }
static inline bool almost_equal(double a, double b, double eps = 1e-12) {
    return dabs(a - b) <= eps * dmax(1.0, dmax(dabs(a), dabs(b)));
}

static std::wstring read_wline() {
    std::wstring s;
    if (!std::getline(std::wcin, s)) throw std::runtime_error("read fail");
    return s;
}
static std::wstring trimws(const std::wstring& s) {
    std::size_t i = 0, j = s.size();
    while (i < j && iswspace(s[i])) ++i;
    while (j > i && iswspace(s[j - 1])) --j;
    return s.substr(i, j - i);
}
static void ensure_numeric_charset(const std::wstring& s) {
    for (wchar_t ch : s) {
        if (iswspace(ch)) continue;
        if ((ch >= L'0' && ch <= L'9') || ch == L'.' || ch == L',' || ch == L'+' || ch == L'-' || ch == L'e' || ch == L'E') continue;
        throw std::invalid_argument("bad");
    }
}
static double read_double_once(const std::wstring& prompt) {
    std::wcout << prompt;
    std::wstring s = trimws(read_wline());
    if (s.empty()) throw std::invalid_argument("empty");
    ensure_numeric_charset(s);
    for (auto& ch : s) if (ch == L',') ch = L'.';
    std::size_t idx = 0;
    double v = std::stod(s, &idx);
    if (idx != s.size()) throw std::invalid_argument("tail");
    if (!is_finite(v)) throw std::invalid_argument("inf");
    return v;
}
static std::size_t read_size_t_once(const std::wstring& prompt) {
    std::wcout << prompt;
    std::wstring s = trimws(read_wline());
    if (s.empty()) throw std::invalid_argument("empty");
    for (wchar_t ch : s) {
        if (iswspace(ch)) continue;
        if (!(ch >= L'0' && ch <= L'9')) throw std::invalid_argument("nan");
    }
    std::size_t idx = 0;
    long long v = std::stoll(s, &idx, 10);
    if (idx != s.size() || v < 0) throw std::invalid_argument("neg");
    return static_cast<std::size_t>(v);
}

static double prompt_double(const std::wstring& prompt) {
    for (;;) {
        try { return read_double_once(prompt); }
        catch (...) { std::wcout << L"Помилка вводу\n"; }
    }
}
static std::size_t prompt_size_t_ge1(const std::wstring& prompt) {
    for (;;) {
        try {
            std::size_t n = read_size_t_once(prompt);
            if (n < 1) throw std::invalid_argument("lt1");
            return n;
        }
        catch (...) {
            std::wcout << L"Помилка вводу\n";
        }
    }
}

class Progression {
protected:
    double a1_;
public:
    explicit Progression(double a1) : a1_(a1) {
        if (!is_finite(a1_)) throw std::invalid_argument("bad a1");
    }
    virtual ~Progression() = default;
    virtual double nth(std::size_t n) const = 0;
    virtual double sum(std::size_t n) const = 0;
    virtual const wchar_t* kind() const = 0;
    double first() const { return a1_; }
};

class ArithmeticProgression : public Progression {
    double d_;
public:
    ArithmeticProgression(double a1, double d) : Progression(a1), d_(d) {
        if (!is_finite(d_)) throw std::invalid_argument("bad d");
    }
    double nth(std::size_t n) const override {
        if (n == 0) throw std::invalid_argument("n0");
        double an = a1_ + (static_cast<double>(n) - 1.0) * d_;
        if (!is_finite(an)) throw std::overflow_error("of");
        return an;
    }
    double sum(std::size_t n) const override {
        if (n == 0) throw std::invalid_argument("n0");
        double sn = 0.5 * static_cast<double>(n) * (2.0 * a1_ + (static_cast<double>(n) - 1.0) * d_);
        if (!is_finite(sn)) throw std::overflow_error("of");
        return sn;
    }
    const wchar_t* kind() const override { return L"Арифметична"; }
    double diff() const { return d_; }
};

class GeometricProgression : public Progression {
    double q_;
public:
    GeometricProgression(double a1, double q) : Progression(a1), q_(q) {
        if (!is_finite(q_)) throw std::invalid_argument("bad q");
    }
    double nth(std::size_t n) const override {
        if (n == 0) throw std::invalid_argument("n0");
        double an = a1_ * std::pow(q_, static_cast<double>(n) - 1.0);
        if (!is_finite(an)) throw std::overflow_error("of");
        return an;
    }
    double sum(std::size_t n) const override {
        if (n == 0) throw std::invalid_argument("n0");
        if (almost_equal(q_, 1.0)) {
            double sn = static_cast<double>(n) * a1_;
            if (!is_finite(sn)) throw std::overflow_error("of");
            return sn;
        }
        else {
            double qn = std::pow(q_, static_cast<double>(n));
            double denom = 1.0 - q_;
            if (almost_equal(denom, 0.0)) throw std::domain_error("zero");
            double sn = a1_ * (1.0 - qn) / denom;
            if (!is_finite(sn)) throw std::overflow_error("of");
            return sn;
        }
    }
    const wchar_t* kind() const override { return L"Геометрична"; }
    double ratio() const { return q_; }
};

struct Record {
    std::size_t id{};
    std::unique_ptr<Progression> prog;
    std::size_t n{};
    double an{};
    double sn{};
};
static std::vector<Record> recs;
static std::size_t next_id = 1;

static void print_full(const Record& r) {
    std::wcout << std::fixed << std::setprecision(6);
    std::wcout << L"ID=" << r.id
        << L" | Тип=" << r.prog->kind()
        << L" | a1=" << r.prog->first();
    if (auto ap = dynamic_cast<const ArithmeticProgression*>(r.prog.get()))
        std::wcout << L" | d=" << ap->diff();
    else if (auto gp = dynamic_cast<const GeometricProgression*>(r.prog.get()))
        std::wcout << L" | q=" << gp->ratio();
    std::wcout << L" | n=" << r.n
        << L" | a_n=" << r.an
        << L" | S_n=" << r.sn << L"\n";
}

static bool push_record(Record&& r) {
    try {
        recs.push_back(std::move(r));
        return true;
    }
    catch (...) {
        std::wcout << L"Помилка вводу\n";
    }
    return false;
}

static void add_AP_flow() {
    for (;;) {
        try {
            double a1 = prompt_double(L"Введіть a1: ");
            double d = prompt_double(L"Введіть d : ");
            std::size_t n = prompt_size_t_ge1(L"Введіть n (>=1): ");
            auto p = std::make_unique<ArithmeticProgression>(a1, d);
            double an = p->nth(n);
            double sn = p->sum(n);
            Record r; r.id = next_id++; r.prog = std::move(p); r.n = n; r.an = an; r.sn = sn;
            if (push_record(std::move(r))) {
                std::wcout << L"[Додано арифметичну прогресію]\n";
                print_full(recs.back());
                break;
            }
        }
        catch (...) {
            std::wcout << L"Помилка вводу\n";
        }
    }
}

static void add_GP_flow() {
    for (;;) {
        try {
            double a1 = prompt_double(L"Введіть a1: ");
            double q = prompt_double(L"Введіть q : ");
            std::size_t n = prompt_size_t_ge1(L"Введіть n (>=1): ");
            auto p = std::make_unique<GeometricProgression>(a1, q);
            double an = p->nth(n);
            double sn = p->sum(n);
            Record r; r.id = next_id++; r.prog = std::move(p); r.n = n; r.an = an; r.sn = sn;
            if (push_record(std::move(r))) {
                std::wcout << L"[Додано геометричну прогресію]\n";
                print_full(recs.back());
                break;
            }
        }
        catch (...) {
            std::wcout << L"Помилка вводу\n";
        }
    }
}

static void list_all() {
    std::wcout << L"\nВсього операцій: " << recs.size() << L"\n";
    for (const auto& r : recs) {
        std::wcout << L"ID=" << r.id << L" | " << r.prog->kind() << L"\n";
    }
}
static void view_by_id() {
    std::size_t id = prompt_size_t_ge1(L"Введіть ID: ");
    for (const auto& r : recs) {
        if (r.id == id) { print_full(r); return; }
    }
    std::wcout << L"Не знайдено ID=" << id << L".\n";
}

int main() {
#ifdef _WIN32
    if (_setmode(_fileno(stdout), _O_U16TEXT) == -1) std::wcout << L"Помилка вводу\n";
    if (_setmode(_fileno(stdin), _O_U16TEXT) == -1)  std::wcout << L"Помилка вводу\n";
    if (_setmode(_fileno(stderr), _O_U16TEXT) == -1) std::wcout << L"Помилка вводу\n";
#endif
    std::wcout << L"=== Прогресії: спрощене меню ===\n"
        L" 1) Додати арифметичну прогресію\n"
        L" 2) Додати геометричну прогресію\n"
        L" 3) Показати усі записи\n"
        L" 4) Пошук за назвою\n"
        L" 0) Вихід\n";

    for (;;) {
        try {
            std::wcout << L"\nВаш вибір: ";
            std::wstring cmd = trimws(read_wline());
            if (cmd == L"0") { std::wcout << L"До побачення!\n"; break; }
            else if (cmd == L"1") { add_AP_flow(); }
            else if (cmd == L"2") { add_GP_flow(); }
            else if (cmd == L"3") { list_all(); }
            else if (cmd == L"4") { view_by_id(); }
            else { std::wcout << L"Невідома команда.\n"; }
        }
        catch (...) {
            std::wcout << L"Помилка вводу\n";
        }
    }
    return 0;
}
