-- Запросы к базе данных автомойки
-- Те же запросы, что и в main.cpp (там вместо значений стоят параметры $1, $2)
-- Запуск: psql -U postgres -d carwash -f queries.sql


-- 1. Все заказы с клиентом, автомобилем, услугой и сотрудником
--    INNER JOIN по пяти таблицам
SELECT o.id, o.order_date, cl.full_name AS client, c.plate,
       s.name AS service, e.full_name AS employee, o.total_price
FROM orders o
INNER JOIN cars c ON o.car_id = c.id
INNER JOIN clients cl ON c.client_id = cl.id
INNER JOIN services s ON o.service_id = s.id
INNER JOIN employees e ON o.employee_id = e.id
ORDER BY o.order_date;


-- 2. Клиенты, у которых нет автомобилей
--    LEFT JOIN + IS NULL
SELECT cl.id, cl.full_name, cl.phone
FROM clients cl
LEFT JOIN cars c ON c.client_id = cl.id
WHERE c.id IS NULL;


-- 3. Количество заказов и выручка по каждой услуге
--    GROUP BY, COUNT, SUM
SELECT s.name, COUNT(o.id) AS orders_count,
       COALESCE(SUM(o.total_price), 0) AS revenue
FROM services s
LEFT JOIN orders o ON o.service_id = s.id
GROUP BY s.name
ORDER BY revenue DESC;


-- 4. Сотрудники, чья выручка больше заданной суммы (здесь 3000)
--    HAVING
SELECT e.full_name, COUNT(o.id) AS orders_count, SUM(o.total_price) AS revenue
FROM employees e
INNER JOIN orders o ON o.employee_id = e.id
GROUP BY e.full_name
HAVING SUM(o.total_price) > 3000
ORDER BY revenue DESC;


-- 5. Средний чек по маркам автомобилей
--    AVG
SELECT c.brand, COUNT(o.id) AS orders_count,
       ROUND(AVG(o.total_price), 2) AS avg_price
FROM cars c
INNER JOIN orders o ON o.car_id = c.id
GROUP BY c.brand
ORDER BY avg_price DESC;


-- 6. Заказы за выбранный период (здесь с 01.11.2025 по 10.11.2025)
--    WHERE + BETWEEN
SELECT o.id, o.order_date, c.plate, s.name AS service, o.total_price
FROM orders o
INNER JOIN cars c ON o.car_id = c.id
INNER JOIN services s ON o.service_id = s.id
WHERE o.order_date::date BETWEEN '2025-11-01' AND '2025-11-10'
ORDER BY o.order_date;


-- 7. Автомобили, которые мыли чаще среднего
--    Подзапрос в HAVING
SELECT c.plate, c.brand, c.model, COUNT(o.id) AS orders_count
FROM cars c
INNER JOIN orders o ON o.car_id = c.id
GROUP BY c.id, c.plate, c.brand, c.model
HAVING COUNT(o.id) > (
    SELECT AVG(cnt) FROM (
        SELECT COUNT(*) AS cnt FROM orders GROUP BY car_id
    ) AS t
)
ORDER BY orders_count DESC;


-- 8. Поиск дубликатов телефонов клиентов
--    GROUP BY + HAVING COUNT(*) > 1
SELECT phone, COUNT(*) AS clients_count
FROM clients
GROUP BY phone
HAVING COUNT(*) > 1;


-- 9. Три самых дорогих заказа
--    ORDER BY + LIMIT
SELECT o.id, o.order_date, c.plate, s.name AS service, o.total_price
FROM orders o
INNER JOIN cars c ON o.car_id = c.id
INNER JOIN services s ON o.service_id = s.id
ORDER BY o.total_price DESC
LIMIT 3;


-- 10. Загруженность всех сотрудников, включая тех, у кого нет заказов
--     RIGHT JOIN
SELECT e.full_name, e.job_title, COUNT(o.id) AS orders_count
FROM orders o
RIGHT JOIN employees e ON o.employee_id = e.id
GROUP BY e.id, e.full_name, e.job_title
ORDER BY orders_count DESC;


-- 11. Поиск автомобиля по госномеру (уязвимая версия из main.cpp)
--     Если ввести ' OR '1'='1 , то запрос превращается в такой:
SELECT c.plate, c.brand, c.model, cl.full_name
FROM cars c
INNER JOIN clients cl ON c.client_id = cl.id
WHERE c.plate = '' OR '1'='1';


-- 12. Поиск автомобиля по госномеру (защищенная версия)
--     В программе вместо значения стоит параметр $1,
--     поэтому введенный текст всегда считается просто строкой
SELECT c.plate, c.brand, c.model, cl.full_name
FROM cars c
INNER JOIN clients cl ON c.client_id = cl.id
WHERE c.plate = 'A123BC77';


-- 13. Добавление клиента (INSERT)
INSERT INTO clients (full_name, phone) VALUES ('Новиков Олег Игоревич', '+7-900-777-77-77');

-- 14. Изменение цены услуги (UPDATE)
UPDATE services SET price = 900 WHERE id = 1;

-- 15. Удаление заказа (DELETE)
DELETE FROM orders WHERE id = 14;
