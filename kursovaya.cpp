#include <iostream>
#include <cmath>
#include <iomanip>
using namespace std;

// функция 
double f(double x)
{
    return 2 * pow(x, 3) - 4 * x + 7;
}

// производная функции
double df(double x)
{
    return 6 * pow(x, 2) - 4;
}

// метод Ньютона
double nwtn(double x0, double Eps, int max_it, int &used_it)
{
    double x_now = x0; // текущее
    double x_last; // предыдущее
    used_it = 0;
    // ограничение числа итераций
    for (; used_it < max_it; used_it++)
    {
        //сохранение значения
        x_last = x_now;
        // производная в текущей точке
        double proiz = df(x_last);
        // равна ли производная нулю??
        if (fabs(proiz) < 0.000000001)
        {
            cout << "Производная близка к нулю на итерации: " << used_it + 1 << " в точке х = " << x_last << endl;
            return x_last;
        }
        // формула Ньютона
        x_now = x_last - f(x_last) / proiz;
        // условие остановки
        if (fabs(x_now - x_last) < Eps && fabs(f(x_now)) < Eps)
        {
            cout << "Метод Ньютона сошелся за " << used_it + 1 << " итераций" << endl;
            return x_now;
        }
    }
    cout << "Метод Ньютона не сошелся за " << max_it << " итераций" << endl;
    return x_now;     
}

//метод хорд
double horda(double a, double b, double Eps, int max_it, int &used_it, int formula_type)
{
    // Инициализация переменных
    double x_last, x_now = (a + b) / 2.0;
    // Проверка начальных условий
    if (f(a) * f(b) >= 0) {
        cout << "Ошибка: f(a) и f(b) должны иметь разные знаки!" << endl;
        used_it = 0;
        return (a + b) / 2.0;
    }
    used_it = 0;
    for (; used_it < max_it; used_it++)
     {
        x_last = x_now;
        // вычисление значений функции на текущих концах
        double fa = f(a);
        double fb = f(b);
        double del = fb - fa;
        // Проверка деления на ноль
        if (fabs(del) < 0.000000001)
        {
            cout << "Ошибка: f(b) - f(a) слишком близко к нулю на итерации: " << used_it + 1 << endl;
            return (a + b) / 2.0;  // Используем середину
        }
        
        // Формула в зависимости от типа
        if (formula_type == 0) 
        {
            // Формула с неподвижным левым концом
            x_now = a - fa * (b - a) / del;
        } else 
        {
            // Формула с неподвижным правым концом
            x_now = b - fb * (b - a) / del;
        }
        
        // Вычисляем f(x) один раз и сохраняем
        double f_at_x = f(x_now);
        
        // Условие остановки
        if (fabs(x_now - x_last) < Eps && fabs(f_at_x) < Eps) 
        {
            cout << "Метод хорд сошелся за " << used_it + 1 << " итераций" << endl;
            return x_now;
        }
        
        // Обновление интервала 
        if (fa * f_at_x < 0) 
        {
            b = x_now;
        } else 
        {
            a = x_now;
        }
    }
    
    cout << "Метод хорд не сошелся за " << max_it << " итераций" << endl;
    return x_now;
}

int main()
{
    cout << "Исследование функции:" << endl;
    cout << endl;
    
    // Инициализация
    // используем такой интервал так как для метода хорд должно выполняться f(a)*f(b)<0 и для быстрой сходимости 
    double a = -2.0;
    double b = -1.0;
    double pribl = (a + b) / 2.0;  // начальное приближение
    int newton_it = 0; // Колтчество итераций в методе Ньютона
    double newton_pribl; // Начальное приближение в методе Ньютона
    int hord_it1 = 0; // Колтчество итераций в методе хорд(левый конец)
    double hord_pribl1; // Начальное приближение в методе хорд(левый конец)
    int hord_it2 = 0; // Колтчество итераций в методе хорд(правый конец)
    double hord_pribl2; // Начальное приближение в методе хорд(правый конец)
    // Точность 
    double Eps = 0.000001;
    int max_it = 100;
    
    // Анализ функции
    cout << "Анализ функции:" << endl;
    cout << endl;
    cout << "f(-5) = " << f(-5) << endl;
    cout << "f(-1) = " << f(-1) << endl;
    cout << "f(0) = " << f(0) << endl;
    cout << "f(1) = " << f(1) << endl;

    cout << "f(5) = " << f(5) << endl << endl;
    
    cout << "Интервал, содержащий корень: [" << a << ", " << b << "]" << endl;
    cout << "Начальное приближение: " << pribl << endl;
    
    // Применяем метод Ньютона
    cout << "Метод Ньютона:" << endl;
    cout << endl;
    newton_pribl = nwtn(pribl, Eps, max_it, newton_it);
    cout << "Приближенное значение корня: " << fixed << setprecision(15) << newton_pribl << endl;
    cout << "f(x) в найденной точке: " << f(newton_pribl) << endl;
    cout << endl;
    // Метод хорд
    cout << "Метод хорд (с неподвижным левым концом):" << endl;
    cout << endl;

    hord_pribl1 = horda(a, b, Eps, max_it, hord_it1, 0);
    cout << "Приближенное значение корня: " << fixed << setprecision(15) << hord_pribl1 << endl;
    cout << "f(x) в найденной точке: " << f(hord_pribl1) << endl;
    cout << endl;

    cout << "Метод хорд (с неподвижным правым концом):" << endl;
    cout << endl;
    hord_pribl2 = horda(a, b, Eps, max_it, hord_it2, 1);
    cout << "Приближенное значение корня: " << fixed << setprecision(15) << hord_pribl2 << endl;
    cout << "f(x) в найденной точке: " << f(hord_pribl2) << endl;
    cout << endl;

    // Сравнение методов
    cout << "Сравнение:" << endl;
    cout << endl;
    cout << "Метод Ньютона: " << newton_it + 1 << " итераций" << endl;
    // используется комбинированный метод хорд, поэтому одинаковые ответы
    cout << "Метод хорд (левый): " << hord_it1 + 1 << " итераций" << endl;
    cout << "Метод хорд (правый): " << hord_it2 + 1 << " итераций" << endl;
    cout << endl;

    cout << "Точное значение корня (с точностью 10^-6): " << fixed << setprecision(6) << newton_pribl << endl;
    
    return 0;
}
