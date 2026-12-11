# Отчёт по лабораторной работе №9. Работа с Git и GitHub

Выполнил: Павленко Вадим Андреевич
Группа: ИКС-632
Репозиторий: https://github.com/Helsyk/Myfish

## Содержание

1. Подготовка (п. 1–8)
2. Оценка 3 (п. 1–17)
3. Ветки (п. 1–17)
4. Оценка 4 (п. 1–23)
5. Ветки и ff-merge (п. 1–19)
6. Оценка 5 (п. 1–12)
7. Merge-конфликты: MergeSort на Python (п. 1–12)
8. Итоговая история репозитория
9. Решённые проблемы
10. Выводы
---
## 1. Проверка установки Git (п. 1)

Проверяем, что Git установлен и доступен из командной строки:

```bash
git --version
```

## 2. Создание репозитория на GitHub (п. 3)

Репозиторий создаётся на GitHub: **New repository** → имя `Myfish`, публичный
доступ, без инициализирующего README (его добавим своими коммитами). После
создания GitHub показывает адрес для клонирования по SSH.
## 3. Инициализация и первые коммиты

Инициализируем репозиторий локально, настраиваем имя и почту, делаем первый
коммит (`0b98264`), добавляем файл отчёта `lab_report.md` (коммит `0c47132`)
и учебный файл `greeting.txt` со строкой в нижнем регистре — на нём будет
строиться работа с ветками.

## 4. Ветвление: feature/uppercase

Создаём ветку `feature/uppercase`, в ней переводим содержимое `greeting.txt`
в верхний регистр и коммитим:

```bash
git switch -c feature/uppercase
git add greeting.txt
git commit -m "Convert to uppercase"   # коммит bb1bd59
```

Перед слиянием убеждаемся, что конвертация сработала:

```bash
cat greeting.txt   # HELLO
```

![Проверка greeting.txt после uppercase](screenshots/103754.png)

Переключаемся на `main` и вливаем ветку — создаётся merge-коммит `2135246`,
в который сходятся линия `main` (`5847a59`) и линия ветки (`bb1bd59`):

```bash
git switch main
git merge feature/uppercase   # Merge made by the 'ort' strategy -> 2135246
```

![История после слияния feature/uppercase](screenshots/103057.png)

Попутная ошибка: пытаемся добавить отчёт по неверному имени файла — Git
справедливо отказывается, потому что отчёт называется `lab_report.md`,
а не `otchet.md`:

```bash
git add otchet.md
# fatal: pathspec 'otchet.md' did not match any files
```

![Ошибка: неверное имя файла](screenshots/105924.png)

## 5. Ветки branch1 и main: планируем конфликт

19.11 создаём ветку `branch1` и записываем в `file.txt` «relevant fact»:

```bash
git switch -c branch1
echo "This is a relevant fact" > file.txt
git add file.txt
git commit -m "Add relevant fact to file.txt"   # 9ded585
```

![Создание branch1 и file.txt](screenshots/115951.png)

![Коммит в branch1](screenshots/120055.png)

Затем, вернувшись в `main`, в тот же файл записываем «indispensable truth» —
коммит `d0f46b4`:

![Коммит того же файла в main](screenshots/120736.png)

История разошлась: обе ветки независимо изменили один и тот же файл, отталкиваясь
от `2135246`:

![Разошедшиеся ветки](screenshots/120850.png)

## 6. Конфликт add/add и его разрешение

Вливаем `branch1` в `main`:

```bash
git merge branch1
# Auto-merging file.txt
# CONFLICT (add/add): Merge conflict in file.txt
```

![Конфликт add/add](screenshots/120941.png)

`git status` показывает состояние слияния: unmerged paths, `both added: file.txt`
(в кадре также виден незатреканный `otchet.md`):

![Статус в состоянии конфликта](screenshots/121130.png)

Открываем `file.txt` в nano, убираем маркеры конфликта и оставляем версию из
`main` — «This is an indispensable truth!»:

![Разрешение конфликта в nano](screenshots/121512.png)

Индексируем результат и завершаем слияние коммитом `3074b16`:

```bash
git add file.txt
git commit -m "Merge branch1, resolve conflict in file.txt"   # 3074b16
```

![Коммит слияния](screenshots/121735.png)

Отправляем результат на сервер:

```bash
git push origin main   # 2135246..3074b16 main -> main
```

![Пуш слитой main](screenshots/121949.png)

## 7. Оценка 3. README.md (п. 1–5)

Файл `README.md` создаётся в корне репозитория: краткое описание проекта,
структура, инструкция по запуску. Файл добавляется в индекс и коммитится:

```bash
nano README.md
git add README.md
git commit -m "Add project README"
git push origin main
```

> >>> [СКРИНШОТ: не снимался — при наличии файла добавьте его сюда]

## 8. Пп. 13–16. Токен доступа и настройка remote

Для аутентификации на GitHub создаётся personal access token
(Settings → Developer settings → Personal access tokens), который затем
используется вместо пароля при работе с удалённым репозиторием.

Проверяем привязку удалённого репозитория:

```bash
git remote -v
# origin  git@github.com:Helsyk/Myfish.git (fetch)
# origin  git@github.com:Helsyk/Myfish.git (push)
```

Так как репозиторий на GitHub переименовывался (изменился регистр имени),
адрес origin обновлён командой:

```bash
git remote set-url origin git@github.com:Helsyk/Myfish.git
```


## Ветки (п. 1–17)

### П. 1. Создание ветки mybranch

Командой `git checkout -b mybranch` создали новую ветку `mybranch` и одновременно переключились на неё — Git подтвердил: `Switched to a new branch 'mybranch'`. Флаг `-b` означает «создать и переключиться» (альтернатива — `git branch mybranch`, затем `git switch mybranch`).

![П. 1 — создание ветки mybranch](screenshots/Снимок%20экрана%202026-11-16%20143013.png)

### П. 2. Просмотр списка веток

`git branch` показал две ветки: `main` и `mybranch`, причём звёздочка отмечает текущую ветку — `mybranch`. Новая ветка создана, мы в ней.

![П. 2 — git branch](screenshots/Снимок%20экрана%202026-11-16%20143728.png)

### П. 3. Переключение на ветку

Команда `git switch mybranch` подтвердила, что мы на нужной ветке (`Already on 'mybranch'`).

![П. 3 — git switch mybranch](screenshots/Снимок%20экрана%202026-11-16%20143805.png)

### П. 4. git status на новой ветке

После переключения на `mybranch` вывод `git status` изменился: теперь «On branch mybranch». При переключении веток меняется только имя активной ветки — Git переносит указатель HEAD.

![П. 4 — git status на mybranch](screenshots/Снимок%20экрана%202026-11-16%20144343.png)

### П. 5. Контроль текущей ветки

`git branch` показывает `* mybranch` — активна наша ветка.

![П. 5 — git branch: активна mybranch](screenshots/Снимок%20экрана%202026-11-16%20144417.png)

### П. 6. Создание file1.txt с именем

На ветке `mybranch` создали файл `file1.txt` с именем студента — «Vadim» — командой `echo "Vadim" > file1.txt`.

![П. 6 — создание file1.txt](screenshots/Снимок%20экрана%202026-11-16%20144625.png)

### П. 7. Индексация и коммит file1.txt

`git add file1.txt` и коммит «Добавлен file1.txt в ветку mybranch» — создан коммит `4c8ca2e`.

![П. 7 — add и коммит file1.txt](screenshots/Снимок%20экрана%202026-11-16%20144741.png)

### П. 8. Журнал после коммита в ветке

`git log --oneline --graph`: сверху коммит `4c8ca2e` (HEAD, `mybranch`), метки `main`, `origin/main` остались на `d91b097` — ветка ушла вперёд.

![П. 8 — git log на mybranch](screenshots/Снимок%20экрана%202026-11-16%20144919.png)

### П. 9. Возврат на главную ветку

`git switch main` — переключение подтверждено, рабочая папка снова отражает состояние `main`.

![П. 9 — git switch main](screenshots/Снимок%20экрана%202026-11-16%20145021.png)

### П. 10. Журнал на main — что изменилось?

`git log --oneline --graph` на `main` показывает три коммита: `d91b097`, `a6a70b9`, `0b98264`. Коммит `4c8ca2e` с `file1.txt` из журнала исчез — он сделан в `mybranch`. История каждой ветки — только её собственные коммиты плюс общий предок.

![П. 10 — git log на main](screenshots/Снимок%20экрана%202026-11-16%20145056.png)

### П. 11. Файл file2.txt в main

Создали `file2.txt`, проиндексировали и закоммитили на `main` — коммит `5847a59`: 1 файл изменён, создан `file2.txt`.

![П. 11 — add и коммит file2.txt](screenshots/Снимок%20экрана%202026-11-16%20145345.png)

### П. 12. Журнал всех веток — ветки разошлись

`git log --oneline --graph --all`: вершина `main` — `5847a59`, вершина `mybranch` — `4c8ca2e`; обе выросли из общего предка `d91b097` (граф `|/`). Истории разделились.

![П. 12 — ветки разошлись](screenshots/Снимок%20экрана%202026-11-16%20145501.png)

### П. 13. Переключение обратно на mybranch

`git switch mybranch` — вернулись на рабочую ветку.

![П. 13 — git switch mybranch](screenshots/Снимок%20экрана%202026-11-16%20145529.png)

### П. 14. Файл file2.txt пропал?

`ls` на `mybranch`: `README.md`, `file1.txt`, `sort.c` — файла `file2.txt` нет. Файл существует только в ветке `main`; при переключении Git «переключил» рабочую папку на снимок коммита `4c8ca2e`, где `file2.txt` ещё не создан. Изоляция файлов между ветками работает.

![П. 14 — ls на mybranch](screenshots/Снимок%20экрана%202026-11-16%20145605.png)

### П. 15. Разница между ветками

`git diff mybranch main`: в `main` удалён `file1.txt` и добавлен `file2.txt` со строкой «Main Branch File». Красным (`-`) помечено то, чего в `main` нет, зелёным (`+`) — то, что есть только в `main`. Порядок аргументов: `git diff A B` показывает, что нужно изменить в `A`, чтобы получить `B`.

![П. 15 — git diff mybranch main](screenshots/Снимок%20экрана%202026-11-16%20145639.png)

### П. 16. Отчётный документ в mybranch

Создали в `mybranch` отчётный файл с заголовком «Отчет по лабораторной работе №9» и перечнем выполненных шагов.

![П. 16 — отчётный файл в nano](screenshots/Снимок%20экрана%202026-11-16%20145951.png)

### П. 17. Отправка main на GitHub

`git push origin main`: 4 объекта, 3 отправлено (362 байта), изменения `d91b097..5847a59` загружены. Контрольный `git status` — ветка синхронизирована с `origin/main`. Снова уведомление «This repository moved» — напоминание о переименовании репозитория (MyFish → Myfish).

![П. 17 — git push origin main](screenshots/Снимок%20экрана%202026-11-16%20151258.png)

---

## Оценка 4 (п. 1–23)

### П. 1–2. Перезапись sort.c: добавлена main()

На ветке `mybranch` открыли `sort.c` в `nano` и перезаписали: добавлена функция `main()` с массивом `int arr[] = {4, 2, 0};` и вызовом `bubbleSort(arr, 3);`.

![П. 1–2 — sort.c с main()](screenshots/Снимок%20экрана%202026-11-16%20151842.png)

### П. 3. Что говорит git diff?

`git diff` показал разницу между рабочей папкой и индексом: закоммиченная версия имела `void bubbleSort(int arr, int n)`, в рабочей папке — `void bubbleSort(int arr[], int n)` плюс добавлена `main()`. Добавленные строки подсвечены зелёным (`+`).

![П. 3 — git diff до индексации](screenshots/Снимок%20экрана%202026-11-16%20151917.png)

### П. 4. Что говорит git diff --staged?

`git diff --staged` вывел пустой результат: в области stage пока нет ничего нового — сравнивать не с чем.

![П. 4 — git diff --staged пуст](screenshots/Снимок%20экрана%202026-11-16%20182906.png)

### П. 5. Добавляем sort.c в staged

`git add sort.c` — изменения попали в область stage.

![П. 5 — git add sort.c](screenshots/Снимок%20экрана%202026-11-16%20182940.png)

### П. 6. git diff после add

`git diff` теперь пуст: рабочая папка и индекс совпадают.

![П. 6 — git diff пуст после add](screenshots/Снимок%20экрана%202026-11-16%20183203.png)

### П. 7. git diff --staged после add

`git diff --staged` теперь показывает ту самую разницу, которую раньше показывал `git diff`: изменение заголовка функции и добавление `main()`. До индексации разницу показывает `git diff`, после — `git diff --staged`.

![П. 7 — git diff --staged после add](screenshots/Снимок%20экрана%202026-11-16%20183324.png)

### П. 8–9. Удаление числа из массива, git diff

Открыли `sort.c` в `nano` и удалили одно число из массива — теперь `int arr[] = {4, 2};` вместо `{4, 2, 0};`. `git diff` показал изменение: красная строка с тремя числами, зелёная — с двумя. Это разница между рабочей папкой и индексом — индекс пока хранит старую версию.

![П. 8–9 — git diff после удаления числа](screenshots/Снимок%20экрана%202026-11-16%20183535.png)

### П. 10. git diff --staged после удаления

`git diff --staged` по-прежнему показывает прежнюю разницу (изменение заголовка функции и добавление `main()` с массивом `{4, 2, 0}`) — удаление числа в индекс не попало. Сравнение идёт между последним коммитом и индексом, рабочая папка в него не входит.

![П. 10 — git diff --staged: старая разница](screenshots/Снимок%20экрана%202026-11-16%20183630.png)

### П. 11–14. Отмена индексации: git restore --staged

`git restore --staged sort.c` убрало изменение из области stage; в `git status` запись о `sort.c` теперь одна — в разделе «Changes not staged for commit». Раньше файл был бы виден дважды: одна запись — проиндексированная версия (с тремя числами), вторая — версия в рабочей папке (с двумя), потому что индекс и рабочее дерево расходились. После restore обе версии «схлопнулись» в одну неиндексированную разницу.

![П. 11–14 — restore --staged и git status](screenshots/Снимок%20экрана%202026-11-16%20184144.png)

### П. 15–16. Индексация, коммит и журнал

Снова `git add sort.c` и `git commit -m "Добавлена функция main()"` — создан коммит `75ccd61` на ветке `mybranch`: 1 файл изменён, добавлено 8 строк. Журнал показывает новый коммит на вершине `mybranch`.

![П. 15–16 — add и коммит main()](screenshots/Снимок%20экрана%202026-11-17%20100050.png)

### П. 17–19. Добавление printf и git status

Добавили в `main()` строку `printf("hello git\n");`. `git status` показывает: ветка `mybranch` опережает `origin/mybranch` на 1 коммит, `sort.c` изменён и не проиндексирован. Содержимое файла с новой строкой видно в редакторе.

![П. 17–19 — printf добавлен, git status](screenshots/Снимок%20экрана%202026-11-17%20100309.png)

### П. 20. Откат изменений: git restore sort.c

`git restore sort.c` перезаписало файл в рабочей папке версией из последнего коммита (`75ccd61`). Строка `printf("hello git\n");` исчезла безвозвратно: она не была ни проиндексирована, ни закоммичена, Git её не сохранил. Вывод: `git restore` безопасен только для изменений, которыми готовы пожертвовать.

![П. 20 — git restore sort.c](screenshots/Снимок%20экрана%202026-11-17%20100333.png)

### П. 21–23. Отправка ветки на GitHub

`git push origin mybranch`: 5 объектов, 3 отправлено (427 байта), изменения `0c47132..75ccd61` загружены — ветка `mybranch` на GitHub обновилась коммитом с функцией `main()`. «Оценка 4» выполнена полностью.

![П. 21–23 — git push origin mybranch](screenshots/Снимок%20экрана%202026-11-17%20100537.png)

---

## Ветки и ff-merge (п. 1–19)

### П. 1. Создание greeting.txt

`echo "hello" > greeting.txt`, затем `git add` и коммит «Add file greeting.txt» — создан коммит `74d2383` на `mybranch`.

![П. 1 — создание greeting.txt](screenshots/Снимок%20экрана%202026-11-17%20100708.png)

### П. 2. Попытка добавить слово hello

`echo "hello" > greeting.txt`, `git add`, `git commit -m "Add content to greeting.txt"` — Git ответил `nothing to commit, working tree clean`. Оператор `>` перезаписывает файл целиком, а файл уже содержал `hello`, поэтому содержимое не изменилось и коммитить нечего. Коммит «Add content to greeting.txt» не создан. Если бы файл дополнялся (`echo "hello" >> greeting.txt`), коммит бы состоялся.

![П. 2 — nothing to commit](screenshots/Снимок%20экрана%202026-11-17%20100915.png)

### П. 3–7. Ветка feature/uppercase и HELLO

`git switch -c feature/uppercase` — создали ветку по соглашению `feature/<что-делаем>` и переключились на неё. В `nano` заменили содержимое `greeting.txt` на `HELLO`; проиндексировали и закоммитили: коммит `bb1bd59` «Convert to uppercase», 1 вставка, 1 удаление.

![П. 3–7 — ветка feature/uppercase и коммит HELLO](screenshots/Снимок%20экрана%202026-11-17%20101517.png)

### П. 8. Список веток

`git branch`: три ветки — `feature/uppercase` (со звёздочкой), `main`, `mybranch`.

![П. 8 — git branch: три ветки](screenshots/Снимок%20экрана%202026-11-17%20101537.png)

### П. 9. Журнал всех веток перед слиянием

`git log --oneline --graph --all` показывает топологию: вершина `feature/uppercase` — `bb1bd59` (HEAD), под ним `74d2383` с меткой `mybranch`, отдельной линией (`|/`) ответвляется `main` с коммитом `5847a59`. Ветки разошлись: главная ветка не знает ни о `greeting.txt`, ни о коммите с заглавными буквами.

![П. 9 — git log --graph --all перед merge](screenshots/Снимок%20экрана%202026-11-17%20101614.png)

### П. 10–13. Слияние веток

Переключились на `main` (`git switch main`) и выполнили `git merge feature/uppercase`. Git открыл редактор с сообщением «Merge branch 'feature/uppercase'» — слияние прошло не в режиме fast-forward: создан merge-коммит с двумя родителями. Вливаемая ветка не является прямым продолжением текущей: у `main` был свой коммит `5847a59` с `file2.txt`, истории разошлись, fast-forward невозможен.

![П. 10–13 — редактор сообщения merge-коммита](screenshots/Снимок%20экрана%202026-11-17%20101812.png)

### П. 14. Содержимое greeting.txt после слияния

`cat greeting.txt` на `main` выводит `HELLO` — изменение из фиче-ветки попало в главную. До слияния на `main` этого файла не существовало.

![П. 14 — cat greeting.txt: HELLO](screenshots/Снимок%20экрана%202026-11-17%20103754.png)

### П. 15. Удаление feature/uppercase

`git branch -d feature/uppercase` — `Deleted branch feature/uppercase (was bb1bd59)`. Флаг `-d` удаляет только полностью слитые ветки. Коммит `bb1bd59` остался в истории, исчезла лишь ссылка-имя.

![П. 15 — удаление ветки](screenshots/Снимок%20экрана%202026-11-17%20102646.png)

### П. 16. Слияние mybranch в main

`git merge mybranch` на `main` — `Already up to date`: после слияния `feature/uppercase` вся история `mybranch` уже содержится в `main`, Git не создаёт дублирующий коммит.

![П. 16 — merge mybranch: already up to date](screenshots/Снимок%20экрана%202026-11-17%20102719.png)

### П. 17–18. Журнал после слияний и отправка на GitHub

`git log --oneline --graph --all`: на вершине merge-коммит `2135246` (HEAD, `main`, `origin/main`). Граф `|\` показывает слияние: ветка `feature/uppercase` влита в `main` через коммит с двумя родителями, вторым родителем остаётся `5847a59`. Merge-коммит уже на GitHub — изменения запушены.

![П. 17–18 — журнал после merge](screenshots/Снимок%20экрана%202026-11-17%20103057.png)

### П. 19. Попытка добавить отчётный файл

`git add otchet.md` — Git ответил `fatal: pathspec 'otchet.md' did not match any files`: файла с таким именем нет. Отчётный документ называется `lab_report.md` и добавлен в `mybranch` ранее. Решение — верное имя файла.

![П. 19 — ошибка add otchet.md](screenshots/Снимок%20экрана%202026-11-17%20105924.png)

---

## Оценка 5 (п. 1–12)

### П. 1–2. Ветка branch1 и file.txt

`git switch -c branch1` — создали ветку для демонстрации конфликта (`Switched to a new branch 'branch1'`). Затем `echo "This is a relevant fact" > file.txt` — первая сторона конфликта.

![П. 1–2 — ветка branch1 и file.txt](screenshots/Снимок%20экрана%202026-11-19%20115951.png)

### П. 3. Коммит в branch1

`git add file.txt` и коммит «Add relevant fact to file.txt» — коммит `9ded585` на `branch1`, создан `file.txt`.

![П. 3 — коммит file.txt в branch1](screenshots/Снимок%20экрана%202026-11-19%20120055.png)

### П. 4–5. Конфликтующая версия в main

`git switch main`, затем запись в `file.txt` другой фразы — «This is an indispensable truth!». Коммит `d0f46b4` на `main`. Файл с одним именем существует в двух разных версиях.

![П. 4–5 — вторая версия file.txt в main](screenshots/Снимок%20экрана%202026-11-19%20120736.png)

### П. 6. Журнал: ветки разошлись

`git log --oneline --graph --all`: вершина `main` — `d0f46b4`, вершина `branch1` — `9ded585`; обе выросли из merge-коммита `2135246`.

![П. 6 — разошедшиеся ветки](screenshots/Снимок%20экрана%202026-11-19%20120850.png)

### П. 7. Merge branch1 — конфликт

`git merge branch1`: Git начал авто-слияние (`Auto-merging file.txt`), но остановился: `CONFLICT (add/add): Merge conflict in file.txt`, `Automatic merge failed`. Файл добавлен в обеих ветках с разным содержимым — Git не может выбрать правильную версию.

![П. 7 — CONFLICT (add/add)](screenshots/Снимок%20экрана%202026-11-19%20120941.png)

### П. 8. git status в состоянии конфликта

`git status`: ветка `main` опережает `origin/main` на 1 коммит, unmerged path `file.txt` со статусом `both added`. Git подсказывает: разрешить конфликт и закоммитить или откатить слияние (`git merge --abort`).

![П. 8 — git status: unmerged paths](screenshots/Снимок%20экрана%202026-11-19%20121130.png)

### П. 9. Разрешение конфликта в file.txt

Открыли `file.txt` в `nano`: маркеры `<<<<<<< HEAD`, версия из `main`, `=======`, версия из `branch1`, `>>>>>>> branch1`. Маркеры удалили, оставили фразу «This is an indispensable truth!» — версию главной ветки. Конфликт разрешён.

![П. 9 — file.txt после разрешения](screenshots/Снимок%20экрана%202026-11-19%20121512.png)

### П. 9–10. Коммит слияния и журнал

`git add file.txt` (сигнал «конфликт закрыт») и `git commit` с сообщением «Merge branch1, resolve conflict in file.txt» — merge-коммит `3074b16` с двумя родителями. `git log --oneline --graph`: в вершине сходятся `d0f46b4` и `9ded585`.

![П. 9–10 — merge-коммит и журнал](screenshots/Снимок%20экрана%202026-11-19%20121735.png)

### П. 11. Отправка main на GitHub

`git push origin main`: 10 объектов, 9 отправлено (866 байта), изменения `2135246..3074b16` загружены — merge-коммит с разрешённым конфликтом на GitHub.

![П. 11 — git push после конфликта](screenshots/Снимок%20экрана%202026-11-19%20121949.png)

### П. 12. Отправка отчётного документа

Выполнили пуш отчётного документа в удалённый репозиторий — отчёт по работе опубликован на GitHub вместе со всеми результатами (финальная отправка отчётного файла показана в разделе MergeSort, п. 12).

---

## Merge-конфликты: MergeSort на Python (п. 1–12)

### П. 1–2. Файл mergesort.py в main

На `main` создали `mergesort.py` с содержимым из `base.py` (заготовка `merge_sort(m)` с пометкой «TODO»). Коммит `df31dfc` «Add base merge_sort»: 1 файл изменён, 3 вставки.

![П. 1–2 — mergesort.py в main](screenshots/Снимок%20экрана%202026-11-19%20122455.png)

### П. 3. Ветка Mergesort-Impl

`git switch -c Mergesort-Impl` — ветка для «второй реализации» сортировки (`Switched to a new branch 'Mergesort-Impl'`).

![П. 3 — создание ветки Mergesort-Impl](screenshots/Снимок%20экрана%202026-11-19%20122553.png)

### П. 4–5. Реализация righty в ветке Mergesort-Impl

Заменили `mergesort.py` кодом из `righty.py` (список сначала делится на правую часть: `right = m[middle:]`). Коммит `29bb255` «Use righty merge sort implementation»: 36 вставок, 3 удаления.

![П. 4–5 — коммит righty](screenshots/Снимок%20экрана%202026-11-19%20123453.png)

### П. 6–7. Реализация lefty в main

На `main` заменили `mergesort.py` кодом из `lefty.py` (первой делится левая часть, последняя четверть называется `last`). Коммит `66e3428` «Use lefty merge sort implementation»: 45 вставок, 3 удаления. Обе ветки содержат несовместимые версии одного файла.

![П. 6–7 — коммит lefty](screenshots/Снимок%20экрана%202026-11-19%20124932.png)

### П. 8. Журнал: ветки разошлись

`git log --oneline --graph`: вершина `main` — `66e3428`, ниже `df31dfc` (base-версия), отдельной «ногой» — `29bb255` из `Mergesort-Impl`.

![П. 8 — разошедшиеся ветки mergesort](screenshots/Снимок%20экрана%202026-11-19%20125135.png)

### П. 9. Список веток

`git branch`: четыре ветки — `Mergesort-Impl`, `branch1`, `main` (активна), `mybranch`.

![П. 9 — git branch: четыре ветки](screenshots/Снимок%20экрана%202026-11-19%20125612.png)

### П. 10. Слияние Mergesort-Impl — конфликт и его разрешение

`git merge Mergesort-Impl` — конфликт: `git status` показывает unmerged path `mergesort.py` со статусом `both modified`; проверка маркеров командой `cat mergesort.py | grep -n "<<<<<<<\|=======\|>>>>>>>"` нашла их на строках 2, 47 и 83.

Открыли файл и устранили оба конфликтных блока. В `merge_sort4` оставили вариант левой реализации: последняя четверть называется `last`, и это имя последовательно использовано и в присваивании, и в итоговом вызове `return list(merge(first, second, third, last))` — согласованность имён внутри функции сохранена, иначе код упал бы с `NameError`. В `merge_sort2` конфликт также устранён.

Затем `git add mergesort.py` и `git commit` — редактор открылся с готовым сообщением «Merge branch 'Mergesort-Impl'» и списком конфликтов; сообщение оставили без изменений. Git создал merge-коммит `08ef358` на `main`.

![П. 10 — статус конфликта и маркеры](screenshots/Снимок%20экрана%202026-11-19%20154744.png)

![П. 10 — разрешённый код mergesort.py](screenshots/Снимок%20экрана%202026-11-19%20160303.png)

![П. 10 — редактор merge-коммита](screenshots/Снимок%20экрана%202026-11-19%20161602.png)

![П. 10 — merge-коммит 08ef358](screenshots/Снимок%20экрана%202026-11-19%20161634.png)

### П. 11. Журнал после слияния и отправка на GitHub

`git log --oneline --graph --decorate`: вершина — merge-коммит `08ef358` (HEAD → `main`), в котором сходятся `29bb255` (`Mergesort-Impl`) и `66e3428` (lefty), предок — `df31dfc`. `git push origin main` загрузил слияние в удалённый репозиторий: на журнале метка `origin/main` стоит на merge-коммите `08ef358` (HEAD → main, origin/main, origin/HEAD).

![П. 11 — журнал с merge-коммитом](screenshots/Снимок%20экрана%202026-11-19%20162903.png)

![П. 11 — origin/main на merge-коммите](screenshots/Снимок%20экрана%202026-11-19%20165209.png)

### П. 12. Коммит отчётного документа и отправка на GitHub

`git status` показал неотслеживаемый файл `otchet.md`. Открыли его в `nano`, проиндексировали и закоммитили: `995f3ae` «Add lab9 report: merge conflicts section». `git push origin main`: 4 объекта, 3 отправлено (282 байта), изменения `08ef358..995f3ae` загружены — все коммиты лабораторной работы находятся на GitHub. Полное наполнение отчёта выполнено финальным коммитом (см. «Решённые проблемы», п. 4). Снова выведено уведомление «This repository moved» — рекомендуется обновить адрес: `git remote set-url origin git@github.com:Helsyk/Myfish.git`.

![П. 12 — пустой коммит отчёта](screenshots/Снимок%20экрана%202026-11-19%20165225.png)

![П. 12 — финальный git push](screenshots/Снимок%20экрана%202026-11-19%20165236.png)

---

## Итоговая история репозитория

`git log --oneline --graph --decorate --all` — полный журнал работы: конфликт add/add в `file.txt`, конфликт content в `mergesort.py`, слияния `feature/uppercase` и `Mergesort-Impl`, ветки `branch1` и `mybranch`, синхронизация `main` с GitHub.

![Итоговая история репозитория](screenshots/Снимок%20экрана%202026-11-19%20165209.png)

---

## Решённые проблемы

1. **Отказ push из-за аутентификации** — GitHub не принимает пароль для операций через HTTPS; решено созданием Personal Access Token и вводом его вместо пароля.
2. **`fatal: pathspec 'otchet.md' did not match any files`** — файл с таким именем отсутствовал; решено использованием верного имени отчётного файла.
3. **`nothing to commit, working tree clean`** — повторная запись `echo "hello" > greeting.txt` не изменила содержимое (оператор `>` перезаписывает файл целиком); коммит не создан, так как пустые коммиты Git не делает.
4. **Пустой коммит отчёта** — файл `otchet.md` добавлен до наполнения (`0 insertions`); решено отдельным коммитом с полным текстом отчёта.
5. **Уведомление «This repository moved»** — репозиторий переименован (MyFish → Myfish); Git автоматически перенаправляет запросы, но адрес стоит обновить: `git remote set-url origin git@github.com:Helsyk/Myfish.git`.
6. **Слияние без fast-forward** — влитая ветка не была прямым потомком `main`, поэтому Git создал merge-коммит с двумя родителями вместо простого перемещения указателя; причина понята и объяснена.
7. **Согласованность имён при разрешении конфликта** — в `merge_sort4` оставлена версия с `last`; имя должно совпадать и в присваивании, и в итоговом вызове, иначе код упадёт с `NameError`.

## Выводы

В ходе работы освоен полный цикл работы с Git: настройка и клонирование репозитория, индексация и коммиты, создание и переключение веток, сравнение веток, слияние (fast-forward и merge-коммит), разрешение merge-конфликтов двух типов (content и add/add), откат изменений (`git restore`, `git restore --staged`) и публикация результатов на GitHub с аутентификацией по Personal Access Token. Установлено, что Git работает с тремя состояниями файла (рабочая папка, индекс, коммит), а команды diff, add и restore лишь перемещают изменения между ними.
