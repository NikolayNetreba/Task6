[![Language](https://img.shields.io/badge/language-C-blue.svg)](https://en.wikipedia.org/wiki/C_(programming_language))

[![GitHub forks](https://img.shields.io/github/forks/NikolayNetreba/Task6)](https://github.com/NikolayNetreba/Task6/network/members)
[![GitHub stars](https://img.shields.io/github/stars/NikolayNetreba/Task6)](https://github.com/NikolayNetreba/Task6/stargazers)
[![GitHub pull requests](https://img.shields.io/github/issues-pr/NikolayNetreba/Task6)](https://github.com/NikolayNetreba/Task6/pulls)
[![GitHub last commit](https://img.shields.io/github/last-commit/NikolayNetreba/Task6)](https://github.com/NikolayNetreba/Task6/commits/main)

# Акинатор

![акинатор](images/akinator.png)

# Постановка задачи:
- :white_check_mark: Сделать акинатора
- :white_check_mark: Сделать валидацию ошибок
- :white_check_mark: Подключить синтез речи

# Общая архитектура
```Akinator
.
|
├── include
|   ├── akinator.h
|   ├── colors.h
|   ├── config.h
|   ├── stack.h
|   ├── tree.h
|   └── verify.h
|
├── obj
|
├── src
|   ├── akinator.cpp
|   ├── main.cpp
|   ├── stack.cpp
|   ├── tree.cpp
|   └── verify.cpp
|
├── tts
|
├── graph.dot
├── graph.png
└── data.txt
```
```tts``` - файлы для синтеза речи

# Компиляция и запуск
- Можно скомпилировать используя makefile - make.
- И запустить -./akinator
- НЕ ЗАБУДТЕ СКАЧАТЬ Piper TTS

# Фичи
- **Пиздит дохуя** - С помощью синтеза речи, он проговаривает все свои реплики.
- **Распечатка графа**
- **Локальные мемы**

# Пример вывода дерева
![tree](images/image.png)

# Пример работы
<details>
<summary>Отгадать слово</summary>

![Work1](images/work1.png)
</details>

<details>
<summary>Дать определение</summary>

![Work2](images/work2.png)
</details>

<details>
<summary>Сравнить объекты</summary>

![Work3](images/work3.png)
</details>

# Пример ошибок
<details>
<summary>Зацикленное дерево</summary>

![Test1](images/test1.png)

</details>

<details>
<summary>Cломанный free (free > capacity or free < 0)</summary>

![Test2](images/test2.png)
</details>

<details>
<summary>Сломанный capacity (capacity < 0) </summary>

![Test3](images/test3.png)
</details>

<details>
<summary>data is NULL</summary>

![Test4](images/test4.png)
</details>

<details>
<summary> Элемент дерева NULL</summary>

![Test5](images/test5.png)
</details>

<details>
<summary>Сломанный ребёнок (child < 0 or child > free) </summary>

![Test6](images/test6.png)
</details>

<details>
<summary>У узла только один ребенок</summary>

![Test7](images/test7.png)
</details>

<details>
<summary>Cломанный корень</summary>

![Test8](images/test8.png)
</details>

# Piper TTS
Для синтеза речи в проекте используется [Piper TTS](https://github.com/OHF-Voice/piper1-gpl.git) — быстрый локальный нейросетевой движок (работает офлайн).
Чтобы всё заработало, скачайте движок и укажите актуальный путь к нему в функции make_aki_speak().

# Благодарности
Спасибо [Майкл Хансен](https://github.com/OHF-Voice/piper1-gpl.git) за разработку Piper TTS

Cпасибо [Тимофею Сидорову](https://github.com/2210223t-lang) за помощь в тестировании при разработки этого проекта

Cпасибо [Деду](https://wiki.mipt.tech/index.php/%D0%94%D0%B5%D0%B4%D0%B8%D0%BD%D1%81%D0%BA%D0%B8%D0%B9_%D0%98%D0%BB%D1%8C%D1%8F_%D0%A0%D1%83%D0%B4%D0%BE%D0%BB%D1%8C%D1%84%D0%BE%D0%B2%D0%B8%D1%87) - За победу.
