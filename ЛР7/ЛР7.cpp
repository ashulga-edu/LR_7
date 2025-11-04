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

#ifdef _WIN32
#include <io.h>
#include <fcntl.h>
#endif

using std::size_t;

static inline bool is_finite(double x) { return std::isfinite(x); }
static inline bool almost_equal(double a, double b, double eps = 1e-12) {
    return std::fabs(a - b) <= eps * std::max(1.0, std::max(std::fabs(a), std::fabs(b)));
}

static std::wstring read_wline() {
    std::wstring s;
    if (!std::getline(std::wcin, s)) throw std::runtime_error("Не вдалося зчитати рядок.");
    return s;
}
static double read_double_line(const std::wstring& prompt) {
    std::wcout << prompt;
    std::wstring s = read_wline();
    size_t idx = 0;
    try {
        double v = std::stod(s, &idx);
        if (idx != s.size()) throw std::invalid_argument("Зайві символи.");
        if (!is_finite(v)) throw std::invalid_argument("Не скінченне число.");
        return v;
    }
    catch (const std::exception& e) {
        throw std::invalid_argument(std::string("Невірне дійсне число: ") + e.what());
    }
}
static size_t read_size_t_line(const std::wstring& prompt) {
    std::wcout << prompt;
    std::wstring s = read_wline();
    size_t idx = 0;
    try {
        long long v = std::stoll(s, &idx, 10);
        if (idx != s.size() || v < 0) throw std::invalid_argument("Очікувалось невід'ємне ціле.");
        return static_cast<size_t>(v);
    }
    catch (const std::exception& e) {
        throw std::invalid_argument(std::string("Невірне ціле число: ") + e.what());
    }
}

class Progression {
protected:
    double a1_;
public:
    explicit Progression(double a1) : a1_(a1) {
        if (!is_finite(a1_)) throw std::invalid_argument("Перший елемент має бути скінченним.");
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
        if (!is_finite(d_)) throw std::invalid_argument("Різниця d має бути скінченною.");
    }
    double nth(std::size_t n) const override {
        if (n == 0) throw std::invalid_argument("n має бути >= 1.");
        double an = a1_ + (static_cast<double>(n) - 1.0) * d_;
        if (!is_finite(an)) throw std::overflow_error("Переповнення при обчисленні a_n (AP).");
        return an;
    }
    double sum(std::size_t n) const override {
        if (n == 0) throw std::invalid_argument("n має бути >= 1.");
        double sn = 0.5 * static_cast<double>(n) * (2.0 * a1_ + (static_cast<double>(n) - 1.0) * d_);
        if (!is_finite(sn)) throw std::overflow_error("Переповнення при обчисленні S_n (AP).");
        return sn;
    }
    const wchar_t* kind() const override { return L"Арифметична"; }
    double diff() const { return d_; }
};

class GeometricProgression : public Progression {
    double q_;
public:
    GeometricProgression(double a1, double q) : Progression(a1), q_(q) {
        if (!is_finite(q_)) throw std::invalid_argument("Відношення q має бути скінченним.");
    }
    double nth(std::size_t n) const override {
        if (n == 0) throw std::invalid_argument("n має бути >= 1.");
        double an = a1_ * std::pow(q_, static_cast<double>(n) - 1.0);
        if (!is_finite(an)) throw std::overflow_error("Переповнення при обчисленні a_n (GP).");
        return an;
    }
    double sum(std::size_t n) const override {
        if (n == 0) throw std::invalid_argument("n має бути >= 1.");
        if (almost_equal(q_, 1.0)) {
            double sn = static_cast<double>(n) * a1_;
            if (!is_finite(sn)) throw std::overflow_error("Переповнення при обчисленні S_n (q≈1).");
            return sn;
        }
        else {
            double qn = std::pow(q_, static_cast<double>(n));
            double denom = 1.0 - q_;
            if (almost_equal(denom, 0.0)) throw std::domain_error("Ділення на нуль у формулі суми (GP).");
            double sn = a1_ * (1.0 - qn) / denom;
            if (!is_finite(sn)) throw std::overflow_error("Переповнення при обчисленні S_n (GP).");
            return sn;
        }
    }
    const wchar_t* kind() const override { return L"Геометрична"; }
    double ratio() const { return q_; }
};

struct Record {
    size_t id{};
    std::unique_ptr<Progression> prog;
    size_t n{};
    double an{};
    double sn{};
};
static std::vector<Record> recs;
static size_t next_id = 1;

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

static void add_AP_flow() {
    double a1 = read_double_line(L"Введіть a1: ");
    double d = read_double_line(L"Введіть d : ");
    size_t n = read_size_t_line(L"Введіть n (>=1): ");

    auto p = std::make_unique<ArithmeticProgression>(a1, d);
    double an = p->nth(n);
    double sn = p->sum(n);

    Record r;
    r.id = next_id++;
    r.prog = std::move(p);
    r.n = n; r.an = an; r.sn = sn;

    recs.push_back(std::move(r));
    std::wcout << L"[Додано арифметичну прогресію]\n";
    print_full(recs.back());
}

static void add_GP_flow() {
    double a1 = read_double_line(L"Введіть a1: ");
    double q = read_double_line(L"Введіть q : ");
    size_t n = read_size_t_line(L"Введіть n (>=1): ");

    auto p = std::make_unique<GeometricProgression>(a1, q);
    double an = p->nth(n);
    double sn = p->sum(n);

    Record r;
    r.id = next_id++;
    r.prog = std::move(p);
    r.n = n; r.an = an; r.sn = sn;

    recs.push_back(std::move(r));
    std::wcout << L"[Додано геометричну прогресію]\n";
    print_full(recs.back());
}

static void list_all() {
    std::wcout << L"\nВсього операцій: " << recs.size() << L"\n";
    for (const auto& r : recs) {
        std::wcout << L"ID=" << r.id << L" | " << r.prog->kind() << L"\n";
    }
}

static void view_by_id() {
    size_t id = read_size_t_line(L"Введіть ID: ");
    for (const auto& r : recs) {
        if (r.id == id) { print_full(r); return; }
    }
    std::wcout << L"Не знайдено ID=" << id << L".\n";
}

int main() {
#ifdef _WIN32
    _setmode(_fileno(stdout), _O_U16TEXT);
    _setmode(_fileno(stdin), _O_U16TEXT);
#endif
    std::locale::global(std::locale("C"));

    std::wcout << L"Прогресії: меню\n"
        L" 1) Додати арифметичну прогресію\n"
        L" 2) Додати геометричну прогресію\n"
        L" 3) Показати усі записи\n"
        L" 4) Пошук за назвою\n"
        L" 0) Вихід\n";

    for (;;) {
        try {
            std::wcout << L"\nВаш вибір: ";
            std::wstring cmd = read_wline();
            if (cmd == L"0") { std::wcout << L"До побачення!\n"; break; }
            else if (cmd == L"1") { add_AP_flow(); }
            else if (cmd == L"2") { add_GP_flow(); }
            else if (cmd == L"3") { list_all(); }
            else if (cmd == L"4") { view_by_id(); }
            else { std::wcout << L"Невідома команда.\n"; }
        }
        catch (const std::invalid_argument& e) {
            std::wcerr << L"[ПОМИЛКА ВВОДУ] " << e.what() << L"\n";
        }
        catch (const std::overflow_error& e) {
            std::wcerr << L"[ПЕРЕПОВНЕННЯ] " << e.what() << L"\n";
        }
        catch (const std::domain_error& e) {
            std::wcerr << L"[НЕКОРЕКТНИЙ ДІАПАЗОН] " << e.what() << L"\n";
        }
        catch (const std::exception& e) {
            std::wcerr << L"[НЕСПОДІВАНА ПОМИЛКА] " << e.what() << L"\n";
        }
    }
    return 0;
}
