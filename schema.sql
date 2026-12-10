-- База данных автомойки
-- Запуск: psql -U postgres -d carwash -f schema.sql

DROP TABLE IF EXISTS orders CASCADE;
DROP TABLE IF EXISTS cars CASCADE;
DROP TABLE IF EXISTS services CASCADE;
DROP TABLE IF EXISTS employees CASCADE;
DROP TABLE IF EXISTS clients CASCADE;

-- Клиенты
CREATE TABLE clients (
    id        SERIAL PRIMARY KEY,
    full_name VARCHAR(100) NOT NULL,
    phone     VARCHAR(20)
);

-- Автомобили (связь с клиентами)
CREATE TABLE cars (
    id        SERIAL PRIMARY KEY,
    plate     VARCHAR(15) NOT NULL UNIQUE,
    brand     VARCHAR(50) NOT NULL,
    model     VARCHAR(50) NOT NULL,
    client_id INT NOT NULL REFERENCES clients(id) ON DELETE CASCADE
);

-- Услуги
CREATE TABLE services (
    id           SERIAL PRIMARY KEY,
    name         VARCHAR(100) NOT NULL,
    price        NUMERIC(10, 2) NOT NULL CHECK (price > 0),
    duration_min INT NOT NULL
);

-- Сотрудники
CREATE TABLE employees (
    id        SERIAL PRIMARY KEY,
    full_name VARCHAR(100) NOT NULL,
    job_title VARCHAR(50) NOT NULL
);

-- Заказы (связь с автомобилями, услугами и сотрудниками)
CREATE TABLE orders (
    id          SERIAL PRIMARY KEY,
    order_date  TIMESTAMP NOT NULL DEFAULT NOW(),
    total_price NUMERIC(10, 2) NOT NULL,
    car_id      INT NOT NULL REFERENCES cars(id) ON DELETE CASCADE,
    service_id  INT NOT NULL REFERENCES services(id),
    employee_id INT NOT NULL REFERENCES employees(id)
);

-- Тестовые данные
INSERT INTO clients (full_name, phone) VALUES
('Иванов Иван Иванович',      '+7-900-111-11-11'),
('Петров Петр Сергеевич',     '+7-900-222-22-22'),
('Сидорова Анна Павловна',    '+7-900-333-33-33'),
('Кузнецов Дмитрий Олегович', '+7-900-444-44-44'),
('Смирнова Елена Викторовна', '+7-900-555-55-55'),
('Попов Алексей Николаевич',  '+7-900-222-22-22');

INSERT INTO cars (plate, brand, model, client_id) VALUES
('A123BC77', 'Toyota',  'Camry',   1),
('B456EK78', 'Kia',     'Rio',     1),
('E789MH99', 'BMW',     'X5',      2),
('K321OP50', 'Lada',    'Vesta',   3),
('M654CT77', 'Toyota',  'Corolla', 4),
('H987YX17', 'Hyundai', 'Solaris', 6),
('T111AA47', 'Kia',     'Ceed',    3),
('O222BB77', 'Skoda',   'Octavia', 4);

INSERT INTO services (name, price, duration_min) VALUES
('Бесконтактная мойка кузова', 800.00,  30),
('Комплексная мойка',          1500.00, 60),
('Химчистка салона',           4500.00, 180),
('Полировка кузова',           6000.00, 240),
('Мойка двигателя',            1200.00, 45);

INSERT INTO employees (full_name, job_title) VALUES
('Сергеев Максим Андреевич', 'Мойщик'),
('Орлова Ольга Ивановна',    'Мойщик'),
('Федоров Игорь Петрович',   'Детейлер'),
('Николаев Павел Юрьевич',   'Администратор');

INSERT INTO orders (order_date, total_price, car_id, service_id, employee_id) VALUES
('2025-11-03 10:15', 800.00,  1, 1, 1),
('2025-11-03 12:00', 1500.00, 3, 2, 2),
('2025-11-05 09:30', 4500.00, 2, 3, 3),
('2025-11-07 14:45', 800.00,  4, 1, 1),
('2025-11-10 11:00', 6000.00, 3, 4, 3),
('2025-11-12 16:20', 1500.00, 5, 2, 2),
('2025-11-15 10:00', 1200.00, 1, 5, 1),
('2025-11-18 13:10', 800.00,  6, 1, 2),
('2025-11-20 15:00', 1500.00, 7, 2, 1),
('2025-11-22 12:30', 4500.00, 8, 3, 3),
('2025-11-25 09:00', 800.00,  1, 1, 2),
('2025-11-28 17:15', 1200.00, 3, 5, 1),
('2025-12-01 10:40', 1350.00, 4, 2, 2),
('2025-12-03 11:30', 800.00,  5, 1, 1);
