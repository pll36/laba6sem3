// Файл с SQL-запросами к базе данных автомойки
// Подключается в main.cpp командой #include "queries.h"
// $1, $2 - параметры, значения для них вводятся в программе

#ifndef QUERIES_H
#define QUERIES_H

#include <string>

// 1. Все заказы с клиентом, авто, услугой и сотрудником (INNER JOIN)
const std::string QUERY1 =
    "SELECT o.id, o.order_date, cl.full_name AS client, c.plate, "
    "       s.name AS service, e.full_name AS employee, o.total_price "
    "FROM orders o "
    "INNER JOIN cars c ON o.car_id = c.id "
    "INNER JOIN clients cl ON c.client_id = cl.id "
    "INNER JOIN services s ON o.service_id = s.id "
    "INNER JOIN employees e ON o.employee_id = e.id "
    "ORDER BY o.order_date";

// 2. Клиенты без автомобилей (LEFT JOIN + IS NULL)
const std::string QUERY2 =
    "SELECT cl.id, cl.full_name, cl.phone "
    "FROM clients cl "
    "LEFT JOIN cars c ON c.client_id = cl.id "
    "WHERE c.id IS NULL";

// 3. Количество заказов и выручка по каждой услуге (GROUP BY, COUNT, SUM)
const std::string QUERY3 =
    "SELECT s.name, COUNT(o.id) AS orders_count, "
    "       COALESCE(SUM(o.total_price), 0) AS revenue "
    "FROM services s "
    "LEFT JOIN orders o ON o.service_id = s.id "
    "GROUP BY s.name "
    "ORDER BY revenue DESC";

// 4. Сотрудники, выручка которых больше введенной суммы (HAVING)
// $1 - минимальная выручка
const std::string QUERY4 =
    "SELECT e.full_name, COUNT(o.id) AS orders_count, SUM(o.total_price) AS revenue "
    "FROM employees e "
    "INNER JOIN orders o ON o.employee_id = e.id "
    "GROUP BY e.full_name "
    "HAVING SUM(o.total_price) > $1::numeric "
    "ORDER BY revenue DESC";

// 5. Средний чек по маркам автомобилей (AVG)
const std::string QUERY5 =
    "SELECT c.brand, COUNT(o.id) AS orders_count, "
    "       ROUND(AVG(o.total_price), 2) AS avg_price "
    "FROM cars c "
    "INNER JOIN orders o ON o.car_id = c.id "
    "GROUP BY c.brand "
    "ORDER BY avg_price DESC";

// 6. Заказы за выбранный период (WHERE + BETWEEN)
// $1 - дата начала, $2 - дата конца
const std::string QUERY6 =
    "SELECT o.id, o.order_date, c.plate, s.name AS service, o.total_price "
    "FROM orders o "
    "INNER JOIN cars c ON o.car_id = c.id "
    "INNER JOIN services s ON o.service_id = s.id "
    "WHERE o.order_date::date BETWEEN $1::date AND $2::date "
    "ORDER BY o.order_date";

// 7. Автомобили, которые мыли чаще среднего (подзапрос)
const std::string QUERY7 =
    "SELECT c.plate, c.brand, c.model, COUNT(o.id) AS orders_count "
    "FROM cars c "
    "INNER JOIN orders o ON o.car_id = c.id "
    "GROUP BY c.id, c.plate, c.brand, c.model "
    "HAVING COUNT(o.id) > ( "
    "    SELECT AVG(cnt) FROM ( "
    "        SELECT COUNT(*) AS cnt FROM orders GROUP BY car_id "
    "    ) AS t "
    ") "
    "ORDER BY orders_count DESC";

// 8. Поиск дубликатов телефонов клиентов (GROUP BY + HAVING COUNT > 1)
const std::string QUERY8 =
    "SELECT phone, COUNT(*) AS clients_count "
    "FROM clients "
    "GROUP BY phone "
    "HAVING COUNT(*) > 1";

// 9. Три самых дорогих заказа (ORDER BY + LIMIT)
const std::string QUERY9 =
    "SELECT o.id, o.order_date, c.plate, s.name AS service, o.total_price "
    "FROM orders o "
    "INNER JOIN cars c ON o.car_id = c.id "
    "INNER JOIN services s ON o.service_id = s.id "
    "ORDER BY o.total_price DESC "
    "LIMIT 3";

// 10. Загруженность всех сотрудников, в том числе без заказов (RIGHT JOIN)
const std::string QUERY10 =
    "SELECT e.full_name, e.job_title, COUNT(o.id) AS orders_count "
    "FROM orders o "
    "RIGHT JOIN employees e ON o.employee_id = e.id "
    "GROUP BY e.id, e.full_name, e.job_title "
    "ORDER BY orders_count DESC";

// 11. Поиск автомобиля по госномеру - УЯЗВИМАЯ версия (SQL-инъекция)
// Это только начало запроса, в программе к нему приклеивается строка от пользователя
const std::string QUERY11_BEGIN =
    "SELECT c.plate, c.brand, c.model, cl.full_name "
    "FROM cars c "
    "INNER JOIN clients cl ON c.client_id = cl.id "
    "WHERE c.plate = '";

// 12. Поиск автомобиля по госномеру - ЗАЩИЩЕННАЯ версия (параметр $1)
const std::string QUERY12 =
    "SELECT c.plate, c.brand, c.model, cl.full_name "
    "FROM cars c "
    "INNER JOIN clients cl ON c.client_id = cl.id "
    "WHERE c.plate = $1";

// 13. Добавление клиента (INSERT)
const std::string QUERY13 =
    "INSERT INTO clients (full_name, phone) VALUES ($1, $2)";

// 14. Изменение цены услуги (UPDATE)
const std::string QUERY14 =
    "UPDATE services SET price = $1::numeric WHERE id = $2::int";

// 15. Удаление заказа (DELETE)
const std::string QUERY15 =
    "DELETE FROM orders WHERE id = $1::int";

// Список услуг (нужен для выбора id перед изменением цены)
const std::string QUERY_SERVICES =
    "SELECT id, name, price FROM services ORDER BY id";

#endif
