#include <iostream>
#include <fstream>
#include <string>
#include <locale.h>
#include <cmath>
using namespace std;

const char *FNAME = "lab3.txt"; // Целые числа
// const char *FNAME = "lab3float.txt"; // Вещественные числа
// const char *FNAME = "lab3big.txt"; // Слишком много данных
// const char *FNAME = "lab3small.txt"; // Недостаточно данных
// const char *FNAME = "lab3BigN.txt"; // N вне диапазона(вверх)
// const char *FNAME = "lab3BigM.txt"; // M вне диапазона(вверх)
// const char *FNAME = "lab3Nnegative.txt"; // N вне диапазона(вниз)
// const char *FNAME = "lab3Mnegative.txt"; // М вне диапазона(низ)
// const char *FNAME = "lab3empty.txt"; // Пустой файл
// const char *FNAME = "lab3NPogr.txt"; // Пограничное N(вверх)
// const char *FNAME = "lab3MPogr.txt"; // Пограничное M(вверх)
// const char *FNAME = "lab3NPogrDown.txt"; // Пограничное N(вниз)
// const char *FNAME = "lab3MPogrDown.txt"; // Пограничное M(вниз)
// const char *FNAME = "lab3Nonly.txt"; // Только значение N
// const char *FNAME = "lab3NMonly.txt"; // Только значение M
// const char *FNAME = "lab3WrongElem.txt"; // Неверное значение элемента в массиве
// const char *FNAME = "lab3WrongN.txt"; // Неверное значение N
//const char *FNAME = "lab3WrongM.txt"; // Неверное значние М 
// const char *FNAME = "lab3NMPogr.txt"; // N и М пограничные(вверх)
// const char *FNAME = "lab3MPogrDown.txt"; // N и М пограничные(вниз)
// const char *FNAME = "lab3AbsProof.txt"; // Доказательство модуля

int main()
{
    setlocale(LC_ALL, "RU");
    int N;                       // N для определения номеров в задании 2 и кол-ва элементов в задании 5
    int M;                       // M для определения номеров в задании 2 и кол-ва элементов в задании 3
    double AVEC[11];     // Массив, заполняемый изначальными данными
    double NEWVEC[11]; // Новый массив, заполняемый согласно заданиюx
    int line_num = 0; // Номер строки в читаемом файле с исходными данными
    string line;      // Значение строки во время чтения файла с исходными данными
    double sum = 0;               // Вычисляемая для задания 3 сумма
    double max_last_elem;         // Переменная для поиска макс.значения
    double max_last_elem_index = 11; // Индекс макс.значения

    ifstream init_file(FNAME);

    // чтение данных из файла
    if (!init_file.is_open())
    {
        cout << "Ошибка! Файл lab3.txt не найден!\n";
        system("Pause");
        return 1;
    } 

    //---------ПЕРВИЧНЫЙ ВХОДНОЙ КОНТРОЛЬ---------
    init_file >> N;
    if (init_file.eof())
    {
        cout << "\nОшибка! В файле lab3.txt отсутствуют данные!\n";
        system("Pause");
        return 2;
    } 
    if (init_file.fail())
    {
        cout << "Ошибка! Неверный тип данных!" << endl;
        system("Pause");
        return 3;
    } 

    cout << "N = " << N << endl;
    if ((N > 11) or (N < 0))
    {
        cout << "Ошибка! N вне диапазона [0, 11]!\n";
        system("Pause");
        return 4;
    } 
    init_file >> M;

    if (init_file.eof())
    {
        cout << "\nОшибка! Недостаточно данных!\n";
        system("Pause");
        return 5;
    } 
    if (init_file.fail())
    {
        cout << "ОШИБКА! Неверный тип данных!" << endl;
        system("Pause");
        return 6;
    } 

    cout << "M = " << M << endl;

    if ((M > 11) or (M < 0))
    {
        cout << "Ошибка! M вне диапазона [0, 11]!\n";
        system("Pause");
        return 7;
    } 
    //---------КОНЕЦ ПЕРВИЧНОГО ВХОДНОГО КОНТРОЛЯ---------
    
    // Перебираем строки файла
    cout << "Исходный массив AVEC: ";

    for (int i = 0; i <= 11; i++)
    {
        if (init_file.eof())
        {
            cout << "\nОшибка! Данных не хватает!\n";
            system("Pause");
            return 8;
        } 
        init_file >> AVEC[i];
        if (init_file.fail())
        {
            cout << "\nОшибка! Тип данных неверный!\n";
            system("Pause");
            return 9;
        } 
        cout << AVEC[i] << " ";
    } 

    if (!init_file.eof())
    {
        cout << "\nОшибка! Данных слишком много! \n";
        system("Pause");
        return 10;
    } 

    
    for (int i = 0; i < 12; i++)
    {
        NEWVEC[i] = ((AVEC[i] + AVEC[11 - i]) / 2.0 + (abs(AVEC[M]) + abs(AVEC[N])) / 2.0); // Вычисляем новый элемент NEWVEC, сразу прибавляем полусумму модулей элементов с номерами M и N
    }

    for (int j = 11; j >= (11 - M); j--)
    {
        sum += NEWVEC[j];
        // Подсчет суммы последних М элементов
    }
    cout << "Новый массив: ";
    for (int j = 0; j < 12; j++)
    {
        cout << NEWVEC[j] << " "; // Вывод масива
    }
    cout << "\n"
         << "Сумма M последних: " << sum;

    max_last_elem = NEWVEC[11];  
    for (int j = 11; j >= 11 - N; j--)
    {
        if (NEWVEC[j] > max_last_elem)
        {
            max_last_elem = NEWVEC[j];
            max_last_elem_index = j;
        }
    }
    cout << "\n"
         << "Номер и значение наибольшего элемента из N последних: " << max_last_elem_index << ", " << max_last_elem << endl;
}
