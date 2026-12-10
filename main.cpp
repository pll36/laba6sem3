// Лабораторная работа №6
// База данных автомойки (PostgreSQL + C++ / libpq)
// Тексты SQL-запросов находятся в файле queries.h

#include <iostream>
#include <string>
#include <cstdlib>
#include <libpq-fe.h>
#include "queries.h"

using namespace std;

// Параметры подключения к БД (поменять под себя)
const char* CONN_INFO = "host=localhost port=5432 dbname=carwash user=postgres password=postgres";

PGconn* conn;  // соединение с базой


// ---------- Вспомогательные функции ----------

// Ввод строки с клавиатуры
string read_line(string text) {
    string s;
    cout << text;
    getline(cin, s);
    return s;
}

// Вывод результата SELECT-запроса в виде таблицы
void print_result(PGresult* res) {
    int rows = PQntuples(res);
    int cols = PQnfields(res);

    if (rows == 0) {
        cout << "Ничего не найдено" << endl;
        return;
    }

    // заголовки столбцов
    for (int j = 0; j < cols; j++) {
        cout << PQfname(res, j);
        if (j < cols - 1) cout << " | ";
    }
    cout << endl;
    cout << "------------------------------------------------------------" << endl;

    // строки
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            cout << PQgetvalue(res, i, j);
            if (j < cols - 1) cout << " | ";
        }
        cout << endl;
    }
    cout << "Всего строк: " << rows << endl;
}

// Выполнить SELECT без параметров
void run_select(string sql) {
    PGresult* res = PQexec(conn, sql.c_str());

    if (PQresultStatus(res) != PGRES_TUPLES_OK) {
        cout << "Ошибка запроса: " << PQerrorMessage(conn) << endl;
    } else {
        print_result(res);
    }
    PQclear(res);
}

// Выполнить SELECT с параметрами ($1, $2, ...)
void run_select_params(string sql, int count, const char* values[]) {
    PGresult* res = PQexecParams(conn, sql.c_str(), count, NULL, values, NULL, NULL, 0);

    if (PQresultStatus(res) != PGRES_TUPLES_OK) {
        cout << "Ошибка запроса: " << PQerrorMessage(conn) << endl;
    } else {
        print_result(res);
    }
    PQclear(res);
}

// Выполнить INSERT / UPDATE / DELETE с параметрами
void run_change(string sql, int count, const char* values[]) {
    PGresult* res = PQexecParams(conn, sql.c_str(), count, NULL, values, NULL, NULL, 0);

    if (PQresultStatus(res) != PGRES_COMMAND_OK) {
        cout << "Ошибка запроса: " << PQerrorMessage(conn) << endl;
    } else {
        cout << "Готово. Изменено строк: " << PQcmdTuples(res) << endl;
    }
    PQclear(res);
}


// ---------- Выполнение запросов (тексты запросов в queries.h) ----------

// Запросы без ввода данных: 1, 2, 3, 5, 7, 8, 9, 10
void show_orders()          { run_select(QUERY1); }
void show_clients_no_cars() { run_select(QUERY2); }
void show_service_revenue() { run_select(QUERY3); }
void show_avg_by_brand()    { run_select(QUERY5); }
void show_frequent_cars()   { run_select(QUERY7); }
void show_duplicate_phones(){ run_select(QUERY8); }
void show_top_orders()      { run_select(QUERY9); }
void show_employee_load()   { run_select(QUERY10); }

// 4. Сотрудники с выручкой больше N
void show_employees_by_revenue() {
    string sum = read_line("Введите минимальную выручку: ");
    const char* values[1] = { sum.c_str() };

    run_select_params(QUERY4, 1, values);
}

// 6. Заказы за период
void show_orders_by_period() {
    string d1 = read_line("Дата начала (ГГГГ-ММ-ДД): ");
    string d2 = read_line("Дата конца (ГГГГ-ММ-ДД): ");
    const char* values[2] = { d1.c_str(), d2.c_str() };

    run_select_params(QUERY6, 2, values);
}

// 11. Поиск по номеру - УЯЗВИМАЯ версия
// Введенная строка вставляется в запрос напрямую, поэтому возможна SQL-инъекция
void search_car_unsafe() {
    cout << "Пример инъекции: ' OR '1'='1" << endl;
    string plate = read_line("Введите госномер: ");

    string sql = QUERY11_BEGIN + plate + "'";

    cout << "Выполняется запрос: " << sql << endl;
    run_select(sql);
}

// 12. Поиск по номеру - ЗАЩИЩЕННАЯ версия
// Используется параметризованный запрос
void search_car_safe() {
    cout << "Пример инъекции: ' OR '1'='1" << endl;
    string plate = read_line("Введите госномер: ");
    const char* values[1] = { plate.c_str() };

    run_select_params(QUERY12, 1, values);
}


// ---------- Добавление, изменение, удаление ----------

// Добавить нового клиента (INSERT)
void add_client() {
    string name = read_line("ФИО клиента: ");
    string phone = read_line("Телефон: ");
    const char* values[2] = { name.c_str(), phone.c_str() };

    run_change(QUERY13, 2, values);
}

// Изменить цену услуги (UPDATE)
void update_price() {
    run_select(QUERY_SERVICES);

    string id = read_line("Введите id услуги: ");
    string price = read_line("Новая цена: ");
    const char* values[2] = { price.c_str(), id.c_str() };

    run_change(QUERY14, 2, values);
}

// Удалить заказ (DELETE)
void delete_order() {
    string id = read_line("Введите id заказа для удаления: ");
    const char* values[1] = { id.c_str() };

    run_change(QUERY15, 1, values);
}


// ---------- Меню ----------

void show_menu() {
    cout << endl;
    cout << "===== АВТОМОЙКА =====" << endl;
    cout << "1  - Все заказы (INNER JOIN)" << endl;
    cout << "2  - Клиенты без автомобилей (LEFT JOIN)" << endl;
    cout << "3  - Выручка по услугам (GROUP BY, SUM, COUNT)" << endl;
    cout << "4  - Сотрудники с выручкой больше N (HAVING)" << endl;
    cout << "5  - Средний чек по маркам авто (AVG)" << endl;
    cout << "6  - Заказы за период (WHERE)" << endl;
    cout << "7  - Авто, которые мыли чаще среднего (подзапрос)" << endl;
    cout << "8  - Дубликаты телефонов клиентов" << endl;
    cout << "9  - Топ-3 самых дорогих заказа" << endl;
    cout << "10 - Загруженность сотрудников (RIGHT JOIN)" << endl;
    cout << "11 - Поиск авто по номеру (УЯЗВИМО, SQL-инъекция)" << endl;
    cout << "12 - Поиск авто по номеру (защищено)" << endl;
    cout << "13 - Добавить клиента" << endl;
    cout << "14 - Изменить цену услуги" << endl;
    cout << "15 - Удалить заказ" << endl;
    cout << "0  - Выход" << endl;
}

int main() {
    // подключаемся к базе данных
    conn = PQconnectdb(CONN_INFO);

    if (PQstatus(conn) != CONNECTION_OK) {
        cout << "Не удалось подключиться к БД: " << PQerrorMessage(conn) << endl;
        PQfinish(conn);
        return 1;
    }
    PQsetClientEncoding(conn, "UTF8");
    cout << "Подключение к базе данных выполнено" << endl;

    int choice = -1;
    while (choice != 0) {
        show_menu();
        choice = atoi(read_line("Ваш выбор: ").c_str());
        cout << endl;

        switch (choice) {
            case 1:  show_orders();               break;
            case 2:  show_clients_no_cars();      break;
            case 3:  show_service_revenue();      break;
            case 4:  show_employees_by_revenue(); break;
            case 5:  show_avg_by_brand();         break;
            case 6:  show_orders_by_period();     break;
            case 7:  show_frequent_cars();        break;
            case 8:  show_duplicate_phones();     break;
            case 9:  show_top_orders();           break;
            case 10: show_employee_load();        break;
            case 11: search_car_unsafe();         break;
            case 12: search_car_safe();           break;
            case 13: add_client();                break;
            case 14: update_price();              break;
            case 15: delete_order();              break;
            case 0:  cout << "Выход из программы" << endl; break;
            default: cout << "Нет такого пункта меню" << endl;
        }
    }

    PQfinish(conn);  // закрываем соединение
    return 0;
}
