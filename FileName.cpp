#include <iostream>
#include <windows.h>
using namespace std;

const int n = 15;

// Всеки елемент от масива gr[] е указател към свързан списък.
// Първият елемент на списъка е самият ВРЪХ (с неговия key).
// Следващите елементи в списъка са СЪСЕДИТЕ му (върховете,
// към които има изходяща дъга).
struct link
{
    char key;    // буква на върха или съседа
    link* next;  // указател към следващия елемент в списъка
} *gr[n];        // един указател за всеки възможен връх

//  ПРОТОТИПИ
void init(link* gr[n]);
int  search_node(link* gr[n], char c);
int  search_arc(link* gr[n], char c1, char c2);
void add_node(link* gr[n], char c);
void add_arc(link* gr[n], char c1, char c2);
void del_node(link* gr[n], char c);
void del_arc(link* gr[n], char c1, char c2);
void list_node(link* gr[n]);
void isolated(link* gr[n]);

void main()
{
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);
    char c, k;
    int m;

    // Задължително инициализираме графа при стартиране,
    // за да не работим с неинициализирана памет
    init(gr);

    do
    {
        cout << "\n\n Главно меню\n\n";
        cout << "1  - Инициализиране\n";
        cout << "2  - Добави връх\n";
        cout << "3  - Добави дъга\n";
        cout << "4  - Изтрий връх\n";
        cout << "5  - Изтрий дъга\n";
        cout << "6  - Търси връх\n";
        cout << "7  - Търси дъга\n";
        cout << "8  - Покажи всички върхове\n";
        cout << "9  - Изолирани върхове\n";
        cout << "10 - Изход\n";
        cout << "\nИзбор: ";
        cin >> m;

        switch (m)
        {
        case 1:
            init(gr);
            cout << "Графът е инициализиран.\n";
            break;

        case 2:
            cout << "Въведи връх (буква): ";
            cin >> c;
            add_node(gr, c);
            break;

        case 3:
            cout << "Въведи начален връх: ";
            cin >> c;
            cout << "Въведи краен връх: ";
            cin >> k;
            add_arc(gr, c, k);
            break;

        case 4:
            cout << "Въведи връх за изтриване: ";
            cin >> c;
            del_node(gr, c);
            break;

        case 5:
            cout << "Въведи начален връх: ";
            cin >> c;
            cout << "Въведи краен връх: ";
            cin >> k;
            del_arc(gr, c, k);
            break;

        case 6:
            cout << "Търси връх: ";
            cin >> k;
            if (search_node(gr, k))
                cout << "Намерен!\n";
            else
                cout << "Не е намерен!\n";
            break;

        case 7:
            cout << "Начален връх: ";
            cin >> c;
            cout << "Краен връх: ";
            cin >> k;
            if (search_arc(gr, c, k))
                cout << "Дъгата съществува!\n";
            else
                cout << "Дъгата не съществува!\n";
            break;

        case 8:
            cout << "Всички върхове: ";
            list_node(gr);
            cout << "\n";
            break;

        case 9:
            isolated(gr);
            break;
        }

    } while (m != 10);

    system("pause");
}

//  ИНИЦИАЛИЗАЦИЯ - всички клетки на масива стават NULL
void init(link* gr[n])
{
    for (int i = 0; i < n; i++)
        gr[i] = NULL;
}

//  ТЪРСЕНЕ НА ВРЪХ
int search_node(link* gr[n], char c)
{
    int flag = 0;
    for (int i = 0; i < n; i++)
        if (gr[i]) 
            if (gr[i]->key == c)
            {
                flag = 1;
                break;
            }
    return flag;
}

//  ТЪРСЕНЕ НА ДЪГА
int search_arc(link* gr[n], char c1, char c2)
{
    int flag = 0;
    if (search_node(gr, c1) && search_node(gr, c2))
    {
        int i = 0;
        while (gr[i] == NULL || gr[i]->key != c1) i++;
        link* p = gr[i];
        while (p->next != NULL && p->key != c2)
            p = p->next;
        if (p->key == c2)
            flag = 1;
    }
    return flag;
}

//  ДОБАВЯНЕ НА ВРЪХ
void add_node(link* gr[n], char c)
{
    if (search_node(gr, c))
    {
        cout << "Върхът вече съществува!\n";
    }
    else
    {
        int j = 0;
        while (j < n && gr[j])
            j++;
        if (j < n && gr[j] == NULL)
        {
            gr[j] = new link;
            gr[j]->key = c;
            gr[j]->next = NULL;
        }
        else
            cout << "Препълване - няма свободно място!\n";
    }
}

//  ДОБАВЯНЕ НА ДЪГА
void add_arc(link* gr[n], char c1, char c2)
{
    if (search_arc(gr, c1, c2))
    {
        cout << "Дъгата вече съществува!\n";
    }
    else
    {
        if (!search_node(gr, c1)) add_node(gr, c1);
        if (!search_node(gr, c2)) add_node(gr, c2);

        int i = 0;
        while (gr[i] == NULL || gr[i]->key != c1) i++;

        // Вмъкваме новия съсед СЛЕД първия връх
        link* p = new link;
        p->key = c2;
        p->next = gr[i]->next;
        gr[i]->next = p;
    }
}

//  ИЗТРИВАНЕ НА ВРЪХ
void del_node(link* gr[n], char c)
{
    if (!search_node(gr, c))
    {
        cout << "Върхът не е в графа!\n";
        return;
    }

    int i = 0;
    while (gr[i] == NULL || gr[i]->key != c) i++;

    //изтриваме целия списък на върха
    link* p;
    while (gr[i] != NULL)
    {
        p = gr[i];
        gr[i] = p->next;
        delete p;
    }

    //изтриваме c от списъците на другите върхове
    for (int j = 0; j < n; j++)
    {
        if (gr[j])
        {
            link* cur = gr[j], * prev = NULL;
            while (cur != NULL && cur->key != c)
            {
                prev = cur;
                cur = cur->next;
            }
            if (cur != NULL && cur->key == c)
            {
                if (prev) prev->next = cur->next;
                delete cur;
            }
        }
    }
}

//  ИЗТРИВАНЕ НА ДЪГА
void del_arc(link* gr[n], char c1, char c2)
{
    if (!search_arc(gr, c1, c2))
    {
        cout << "Дъгата не е в графа!\n";
        return;
    }

    int i = 0;
    while (gr[i] == NULL || gr[i]->key != c1) i++;

    link* p = gr[i], * q = NULL;
    while (p->key != c2)
    {
        q = p;
        p = p->next;
    }
    q->next = p->next;
    delete p;
}

//  ИЗВЕЖДАНЕ НА ВСИЧКИ ВЪРХОВЕ
void list_node(link* gr[n])
{
    cout << "\n";
    for (int i = 0; i < n; i++)
        if (gr[i])
            cout << gr[i]->key << " ";
}

//  ИЗОЛИРАНИ ВЪРХОВЕ  <-- НОВА ФУНКЦИЯ
void isolated(link* gr[n])
{
    int count = 0;   // брояч на намерените изолирани върхове

    cout << "\nИзолирани върхове: ";

    // Обхождаме всяка клетка на масива (всеки потенциален връх)
    for (int i = 0; i < n; i++)
    {
        if (gr[i] == NULL)
            continue;   // клетката е празна, прескачаме

        //Проверка за изходящи дъги
        if (gr[i]->next != NULL)
            continue;

        //Проверка за входящи дъги
        int hasIncoming = 0;

        for (int j = 0; j < n; j++)
        {
            if (gr[j] == NULL || j == i)
                continue;

            link* p = gr[j]->next;
            while (p != NULL)
            {
                if (p->key == gr[i]->key)
                {
                    hasIncoming = 1;   // намерихме входяща дъга!
                    break;
                }
                p = p->next;
            }

            if (hasIncoming) break;   // няма смисъл да продължаваме
        }

        // Ако и двете условия са изпълнени -> изолиран връх!
        if (!hasIncoming)
        {
            cout << gr[i]->key << " ";
            count++;
        }
    }

    if (count == 0)
        cout << "няма";

    cout << "\nБрой изолирани върхове: " << count << "\n";
}