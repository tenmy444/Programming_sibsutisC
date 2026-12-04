# Лабораторная работа 9. Оценка 4

## Часть 1. sort.c и git diff

### Пункт 1. Переключение на mybranch

![git status](img/b2_1.png)

Переключился на `mybranch`. Ветка соответствует `origin/mybranch`, каталог чист.

### Пункт 2. Функция main

![sort.c с main](img/b2_2.png)

В `sort.c` добавлена `main()` с массивом `int a[] = {4, 2, 0};` и вызовом функции сортировки.

### Пункты 3-4. git diff и git diff --staged

![git diff и git diff --staged](img/b2_3-4.png)

`git diff` показывает добавленные строки: `#include <stdio.h>` и `main()`. `git diff --staged` пустой: в stage ничего нет.

### Пункты 5-7. git add, git diff, git diff --staged

![git add, git diff, git diff --staged](img/b2_5-7.png)

После `git add sort.c` `git diff` пустой (рабочая папка совпадает со stage), а `git diff --staged` показывает добавленные `#include` и `main()`.

### Пункт 8. Удалено число из массива

![массив без числа](img/b2_8.png)

Из массива удалено число: `int a[] = {4, 0};`.

### Пункты 9-10. git diff и git diff --staged

![git diff и git diff --staged](img/b2_9-10.png)

`git diff` показывает только замену массива `{4, 2, 0}` на `{4, 0}`. `git diff --staged` по-прежнему показывает добавление `#include` и `main()` с исходным массивом.

### Пункт 11. Объяснение

У файла две версии: в stage лежит версия с массивом `{4, 2, 0}` (на момент `git add`), в рабочей папке версия с `{4, 0}`. `git diff` сравнивает рабочую папку со stage, поэтому показывает только удаление числа. `git diff --staged` сравнивает stage с последним коммитом, поэтому показывает добавление `main()`. Правки после `git add` в stage не попадают, пока файл не будет добавлен снова.

### Пункт 12. sort.c дважды в git status

![git status](img/b2_12.png)

`sort.c` указан в двух разделах: как добавленный в stage и как изменённый, но не добавленный. Это две разные версии файла.

### Пункты 13-14. git restore --staged

![git restore --staged и git status](img/b2_13-14.png)

`git restore --staged sort.c` убрал файл из stage, правки в рабочей папке остались. Теперь `sort.c` указан один раз: изменён, но не в stage.

### Пункт 15. Индексация и коммит

![git add и git commit](img/b2_15.png)

Изменение добавлено в stage и закоммичено (`b978253`, «Добавил main в sort.c»).

### Пункт 16. Журнал

![git log](img/b2_16.png)

В журнале появился новый коммит, `HEAD` и `mybranch` указывают на него.

### Пункты 17-19. printf, содержимое файла и git status

![printf в main](img/b2_17.png)
![cat sort.c и git status](img/b2_18-19.png)

В `main()` добавлена строка `printf("hello git\n");`. `cat sort.c` показывает файл с новой строкой, `git status` сообщает, что `sort.c` изменён и не в stage.

### Пункты 20-22. git restore

![git restore, cat sort.c, git status](img/b2_20-22.png)

`git restore sort.c` отменил изменения в рабочей папке: строка `printf` исчезла, `git status` показывает, что изменений нет.

### Пункт 23. Push

![git push](img/b2_23.png)

Ветка `mybranch` отправлена на GitHub командой `git push`.

## Часть 2. Ветки и ff-merge

### Пункты 1-2. greeting.txt

![greeting.txt](img/m1.png)
![hello в greeting.txt](img/m2.png)

На `main` создан и закоммичен пустой `greeting.txt` (`62f6882`), затем в него записано `hello` (`bb018ab`, «Add content to greeting.txt»).

### Пункты 3-5. Ветка feature/uppercase

![feature/uppercase и git status](img/m3-5.png)

`git switch -c feature/uppercase` создаёт ветку и сразу переключает на неё. `git status` показывает текущую ветку `feature/uppercase`.

### Пункты 6-7. HELLO

![HELLO в greeting.txt](img/m6-7.png)

На `feature/uppercase` текст в `greeting.txt` заменён на `HELLO` и закоммичен (`ae4d5c7`).

### Пункты 8-9. Ветки и граф

![git branch и git log --graph --all](img/m8-9.png)

`git branch` показывает три ветки. В графе `feature/uppercase` на один коммит впереди `main`.

### Пункты 10-11. Возврат на main

![switch main и cat greeting.txt](img/m10-11.png)

На `main` в `greeting.txt` по-прежнему `hello`: изменение есть только в `feature/uppercase`.

### Пункты 12-14. Сравнение и fast-forward

![diff, merge, cat](img/m12-14.png)

`git diff main feature/uppercase` показывает замену `hello` на `HELLO`. Слияние прошло как fast-forward: `main` не получала новых коммитов, поэтому git просто сдвинул её указатель на последний коммит ветки. Теперь `greeting.txt` содержит `HELLO`.

### Пункты 15-16. Удаление ветки и merge mybranch

![git branch -d и git merge mybranch](img/m15-16.png)

Ветка `feature/uppercase` удалена командой `git branch -d`, так как уже слита. Слияние `mybranch` в `main` не fast-forward: ветки разошлись, поэтому git создал merge-коммит. Конфликтов не было.

### Пункт 17. Журнал после слияния

![git log --graph --all](img/m17.png)

В графе виден merge-коммит `Merge branch 'mybranch'`, в котором сходятся истории `main` и `mybranch`.

### Пункт 18. Push main

![git push origin main](img/m18.png)

Изменения `main` отправлены на GitHub командой `git push origin main`.

### Пункт 19. Документ с результатами

Документы `README.md`, `screenshots.md`, `grade_four_git.md` и папка `img` закоммичены и отправлены на GitHub командой `git push`.