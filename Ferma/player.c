#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <windows.h>
#include "player.h"
#include "utils.h"

Profession profession_choice(void)
{
    int tmp;
    for (;;) {
        printf("Введите номер специальности/профессии, за которую хотите играть:\n");
        printf("[1] Фермер\n[2] Лесоруб\n[3] Шахтёр\n[4] Разведчик\n");

        if (scanf("%d", &tmp) != 1)
        {
            clear_buffer();
            printf("Некорректный ввод.\n");
            continue;
        }

        if (tmp >= 1 && tmp <= 4) {
            clear_buffer();
            return (Profession)tmp; // <--- Просто возвращаем tmp
        }
        printf("Нужно число от 1 до 4.\n");
    }
}
void create_player(Player** p) 
{
    *p = (Player*)malloc(sizeof(Player)); //выделяем память под структуру 
    if (*p == NULL) 
    {
        printf("Ошибка: не удалось выделить память под игрока\n");
        return;
    }
    printf("Введите имя фермера: ");
    fgets((*p)->name, MAX_FARMER_NAME, stdin);
    for (int i = 0; (*p)->name[i] != '\0'; i++) 
    {
        if ((*p)->name[i] == '\n') {
            (*p)->name[i] = '\0';
            break;
        }
    }
    Profession prof = profession_choice();

    switch (prof)
    {
    case FARMER:
    {
        (*p)->cls = (Profession_desc)
        {
            .bonus_hp = 20,
            .bonus_stamina = 10,
            .farmer_bonus = 1,
            .lumberjack_bonus = 0,
            .miner_bonus = 0,
            .scout_bonus = 0
        };
        break;
    }
    case LUMBERJACK:
    {
        (*p)->cls = (Profession_desc)
        {
            .bonus_hp = 10,
            .bonus_stamina = 20,
            .farmer_bonus = 0,
            .lumberjack_bonus = 1,
            .miner_bonus = 0,
            .scout_bonus = 0
        };
        break;
    }
    case MINER:
    {
        (*p)->cls = (Profession_desc)
        {
            .bonus_hp = 15,
            .bonus_stamina = 15,
            .farmer_bonus = 0,
            .lumberjack_bonus = 0,
            .miner_bonus = 1,
            .scout_bonus = 0
        };
        break;
    }
    case SCOUT:
    {
        (*p)->cls = (Profession_desc)
        {
            .bonus_hp = 0,
            .bonus_stamina = 25,
            .farmer_bonus = 0,
            .lumberjack_bonus = 0,
            .miner_bonus = 0,
            .scout_bonus = 1
        };
        break;
    }
    }
    (*p)->max_hp = 100 + (*p)->cls.bonus_hp;
    (*p)->hp = (*p)->max_hp;
    (*p)->max_stamina = 50 + (*p)->cls.bonus_stamina;
    (*p)->stamina = (*p)->max_stamina;
    (*p)->gold = 0;
    (*p)->attack = 5;
    (*p)->defense = 2;

    (*p)->stats.steps = 0;
    (*p)->stats.total_resources = 0;
    (*p)->stats.total_monsters = 0;
    (*p)->stats.max_floor = 1;
    (*p)->stats.max_damage = 0;
    (*p)->stats.max_hurt = 0;
    (*p)->stats.floor_time_record = 0;
    (*p)->stats.total_time = 0;
    int start_inventory[MAX_ITEMS] = { 0,1,2,3,4,5,6,7,8,9 }; // ID предметов
    for (int i = 0; i < MAX_ITEMS; i++) 
    {
        (*p)->inventory[i] = start_inventory[i]; //копируем инвентарь в структуру 
    }
    printf("Персонаж %s успешно создан!\n", (*p)->name);
}
void print_player_card(Player* p, int day, int hour, char item_names[MAX_ITEMS][MAX_NAME_LEN]) {
    if (p == NULL) 
    {
        printf("Ошибка: персонаж не создан!\n");
        return;
    }
    printf("\n=== КАРТОЧКА ПЕРСОНАЖА ===\n");
    printf("Имя: %s\n", p->name);
    printf("Здоровье: %d/%d\n", p->hp, p->max_hp);
    printf("Выносливость: %d/%d\n", p->stamina, p->max_stamina);
    printf("Золото: %d\n", p->gold);
    printf("Текущее время: День %d, %02d:00\n", day, hour);
    printf("Шагов сделано: %d\n", p->stats.steps);
    printf("Добыто ресурсов: %d\n", p->stats.total_resources);
    printf("Побеждено монстров: %d\n", p->stats.total_monsters);
    printf("Максимальный этаж: %d\n", p->stats.max_floor);
    printf("Макс. нанесённый урон: %d\n", p->stats.max_damage);
    printf("Макс. полученный урон: %d\n", p->stats.max_hurt);

    if (p->stats.floor_time_record > 0)
        printf("Рекорд скорости этажа: %d сек.\n", p->stats.floor_time_record);
    else
        printf("Рекорд скорости этажа: нет\n");

    printf("Общее время в игре: %d мин. %d сек.\n", p->stats.total_time / 60, p->stats.total_time % 60);
    const char* prof_name = "Неизвестно"; // на случай, если флаги сбились
    if (p->cls.farmer_bonus)          prof_name = "Фермер";
    else if (p->cls.lumberjack_bonus) prof_name = "Лесоруб";
    else if (p->cls.miner_bonus)      prof_name = "Шахтёр";
    else if (p->cls.scout_bonus)      prof_name = "Разведчик";
    printf("Профессия: %s\n", prof_name);

    printf("Инвентарь:\n");
    for (int i = 0; i < MAX_ITEMS; i++)
    {
        int id = p->inventory[i];
        if (id >= 0 && id < MAX_ITEMS)
            printf("  Слот %d: %s\n", i, item_names[id]);
        else
            printf("  Слот %d: Неизвестный предмет [%d]\n", i, id);
    }
}
void delete_player(Player** p) //принимает адрес указателя на игрока 
{ 
    if (*p != NULL) 
    {
        printf("Память структуры по адресу %p освобождена\n", (void*)*p); //%p-вывод адреса памяти 
        free(*p);
        *p = NULL;
    }
}

void handle_create_player(Player** p)
{
    if (*p != NULL) // Если персонаж уже есть
    {
        printf("Персонаж уже существует. Точно удалить и создать нового? (1 - Да, 0 - Нет): ");
        int confirm;

        if (scanf("%d", &confirm) != 1)
        {
            clear_buffer();
            printf("Некорректный ввод.\n");
            return;
        }
        clear_buffer(); 

        if (confirm == 1) {
            delete_player(p);
            create_player(p);
        }
        else
        {
            printf("Создание отменено.\n");
        }
    }
    else // Если персонажа еще нет
    {
        create_player(p);
    }
}

void item_place(Player* p)
{
    if (p == NULL)
    {
        printf("Сначала создайте персонажа!\n");
        return;
    }

    int item_id;
    int slot_id;

    printf("Выберите слот, в который хотите положить предмет : ");
    if (!fool_check(scanf("%d", &slot_id)))
        return;

    printf("Выберите ID предмета, который хотите положить в этот слот : ");
    if (!fool_check(scanf("%d", &item_id)))
        return;

    if (item_id >= 0 && item_id < MAX_ITEMS && slot_id >= 0 && slot_id < MAX_ITEMS)
    {
        p->inventory[slot_id] = item_id;
        printf("Предмет установлен в слот %d.\n", slot_id);
    }
    else
    {
        printf("Вы ввели неправильное значение слота или ID предмета.\n");
    }
}

void item_drop(Player* p)
{
    if (p == NULL)
    {
        printf("Сначала создайте персонажа!\n");
        return;
    }

    int drop_choice;
    printf("Введите слот, предмет из которого нужно выбросить : ");
    if (!fool_check(scanf("%d", &drop_choice)))
        return;

    if (drop_choice >= 0 && drop_choice < MAX_ITEMS)
    {
        p->inventory[drop_choice] = 0;
        printf("Слот %d очищен.\n", drop_choice);
    }
    else
    {
        printf("Вы ввели неверное значение.\n");
    }
}

void unique_finder(Player* p)
{
    if (p == NULL)
    {
        printf("Сначала создайте персонажа!\n");
        return;
    }

    int counts[MAX_ITEMS] = { 0 };
    for (int i = 0; i < MAX_ITEMS; i++)
    {
        if (p->inventory[i] != 0)
            counts[p->inventory[i]]++;
    }

    printf("Уникальные находки:\n");
    for (int id = 1; id < MAX_ITEMS; id++)
    {
        if (counts[id] > 0)
            printf("ID предмета: %d (%s), количество повторов: %d\n", id, item_names[id], counts[id]);
    }
}