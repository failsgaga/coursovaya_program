# Курсовая — вычисление периметров

Модуль подключён к серверу rest-c. Исходный проект преподавателя указан в README.md. Добавлены variant_mine.hpp, примеры в веб-интерфейсе и HTTP-проверки.

## Запуск на Windows

1. Установите CMake и Visual Studio Build Tools с компонентом «Разработка классических приложений на C++», если они ещё не установлены.
2. Распакуйте архив целиком.
3. Откройте PowerShell в распакованной папке и выполните `powershell -ExecutionPolicy Bypass -File .\start_windows.ps1`.
4. Оставьте окно сервера открытым. Откройте frontend/index.html в браузере. Войдите через «Вход в систему» с логином user1 и паролем user1 при первой инициализации базы.
5. Выберите фигуру в разделе индивидуального задания и отправьте запрос. Историю можно открыть там же.

## Проверки

При работающем сервере выполните в другом окне PowerShell `python checks/test_api.py`. При необходимости задайте REST_USER и REST_PASSWORD в переменных среды. Проверки создают записи в истории пользователя.

Сборка и HTTP-проверки выполнены в Linux с GCC и SQLite. Результат сохранён в checks/results-linux.txt. На Windows сборка отдельно не проверялась.

## Формат запросов

POST /api/v1.1/works/calc-individual с заголовками Content-Type: application/json и Authorization: Bearer <токен>.

Примеры JSON

- {"shape":"square","a":5}
- {"shape":"rectangle","a":6,"b":4}
- {"shape":"triangle","a":3,"b":4,"c":5}
- {"shape":"circle","radius":2}
- {"shape":"circle","diameter":4}

Для окружности передаётся только радиус или только диаметр. В ответе поле perimeter.

## Linux

Установите CMake, GCC и заголовки SQLite. Выполните `cmake -S . -B build`, затем `cmake --build build` и `./build/rest_server` из корня проекта.

Встроенный блок проверок доступен пользователю с ролью admin или owner по маршруту GET /api/v1.1/admin/run-tests. При проверке в Linux успешно выполнено 40 из 40 проверок.

Исходный коммит преподавателя — ecd9a1734ce8bc9ba4f27c028f2a1679d1aed6f4.
