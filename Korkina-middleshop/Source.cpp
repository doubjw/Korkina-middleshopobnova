#include <iostream>
#include <Windows.h>
#include <string>
#include <iomanip>

void Start();
bool Login();
void CreateStorage();
void ShowStorage();
void ShowSuperAdminMenu();
inline void Getline(std::string& str);
void Error();

// учётные записи
size_t userSize = 2;
std::string userStatus[3]{ "Супер администратор", "Администратор", "Сотрудник" };
std::string* loginArray = new std::string[userSize]{ "admin", "user" };
std::string* passwordArray = new std::string[userSize]{ "admin", "user" };
std::string* statusArr = new std::string[userSize]{ userStatus[0], userStatus[2] };
std::string currentStatus;

// ---------------------------------------------------------------------------------

// склад
size_t storageSize = 0;
size_t maxItemSize = 199;
unsigned int* idArr = nullptr;
std::string* nameArr = nullptr;
double* priceArr = nullptr;
unsigned int* countArr = nullptr;
bool isStorageCreated = false;

template<typename ArrType>
void FillArr(ArrType* dinamicArr, const ArrType* staticArr, size_t arraySize)
{
    for (size_t i = 0; i < arraySize; i++)
    {
        dinamicArr[i] = staticArr[i];
    }
}

int main()
{
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);
    srand(static_cast<unsigned int>(time(NULL)));

    Start();

    delete[] loginArray;
    delete[] passwordArray;
    delete[] statusArr;
    delete[] idArr;
    delete[] nameArr;
    delete[] priceArr;
    delete[] countArr;

    return 0;
}

void Start()
{
    std::cout << "\n\n\n\t\tDota Market\n\n\n";
    std::string choose;

    if (Login())
    {
        if (currentStatus == userStatus[0])
        {
            while (true)
            {
                std::cout << "Выберите тип склада\n1 - Готовый, 2 - Новый\nВвод: ";
                Getline(choose);

                if (choose == "1")
                {
                    CreateStorage();
                    ShowStorage();
                    break;
                }
                else if (choose == "2")
                {
                    // создание нового склада
                    break;
                }
                else
                {
                    Error();
                }
            }
        }
        else if (currentStatus == userStatus[1])
        {
            CreateStorage();
            ShowStorage();
        }
        else if (currentStatus == userStatus[2])
        {
            CreateStorage();
            ShowStorage();
        }
    }
    else
    {
        system("cls");
        std::cout << "Завершение работы\n";
        Sleep(2000);
        system("cls");
    }
}

bool Login()
{
    std::string login, password;

    while (true)
    {
        std::cout << "Введите логин: ";
        Getline(login);
        std::cout << "Введите пароль: ";
        Getline(password);

        if (login == "exit" && password == "exit")
        {
            currentStatus = "";
            return false;
        }

        for (size_t i = 0; i < userSize; i++)
        {
            if (login == loginArray[i] && password == passwordArray[i])
            {
                system("cls");
                std::cout << "Пользователь: " << loginArray[i] << "\n\nДобро пожаловать!\n\n";
                std::cout << "Ваш статус: " << statusArr[i] << "\n\n";
                currentStatus = statusArr[i];
                return true;
            }
        }
        Error();
    }
}

void CreateStorage()
{
    const unsigned int staticSize = 10;

    unsigned int id[staticSize]{ 1, 2, 3, 4, 5, 6, 7, 8, 9, 10 };
    std::string name[staticSize]
    {
        "Малиновый рулет", "Кукис", "Пиво", "Какао", "Кофе", "Морс чёрная смородина",
        "Чизкейк Нью-Йорк", "Шоколадный тарт", "Маффин с чёрной смородиной",
        "Зелёный чай с лесными ягодами"
    };
    double price[staticSize]{ 320, 120, 100, 350, 220, 55, 250, 200, 60, 40 };
    unsigned int count[staticSize]{ 20, 10, 15, 3, 2, 50, 25, 8, 60, 40 };

    delete[] idArr;
    delete[] nameArr;
    delete[] countArr;
    delete[] priceArr;

    storageSize = staticSize;
    idArr = new unsigned int[storageSize];
    nameArr = new std::string[storageSize];
    countArr = new unsigned int[storageSize];
    priceArr = new double[storageSize];

    FillArr(idArr, id, storageSize);
    FillArr(nameArr, name, storageSize);
    FillArr(countArr, count, storageSize);
    FillArr(priceArr, price, storageSize);

    isStorageCreated = true;
    std::cout << "Склад создан успешно!\n";
}

void ShowStorage(int mode)
{
    if (mode == 0)
    {
        for (size_t i = 0; i < storageSize; i++)
        {
            system("pause");
            system("cls");
        }
    }
    else if (mode == 1)
    {
        std::cout << "ID\t" << std::left << std::setw(25) << "Название товара\t\t" << "Количество\n";
        for (size_t i = 0; i < storageSize; i++)
        {
            std::cout << idArr[i] << "\t" << std::left << std::setw(25) << nameArr[i] << "\t" << countArr[i] << "\n";
        }
    }
    else if (mode == 2)
    {
        std::cout << "ID\t" << std::left << std::setw(25) << "Название товара\t\t" << "Количество\n";
        for (size_t i = 0; i < storageSize; i++)
        {
            std::cout << idArr[i] << "\t" << std::left << std::setw(25) << nameArr[i] << "\t" << countArr[i] << "\n";
        }
    }
}

void AddStorageItem()
{
    std::string chooseId, chooseCount;
    unsigned int id = 0, count = 0;

    while (true)
    {
        system("cls");
        ShowStorage(1);
        std::cout << "Введите id товара или exit для выхода: ";
        Getline(chooseId);
        std::cout << "Введите количество товара для пополнения: ";
        Getline(chooseCount);

        if (chooseId == "exit")
        {
            std::cout << "Отмена операции пополнения склада!";
            Sleep(1500);
            system("cls");
            break;
        }

        if (IsNumber(chooseId) && IsNumber(chooseCount))
        {
            id = std::stoi(chooseId) - 1;
            count = std::stoi(chooseCount);

            if (id < 0 || id > storageSize - 1 || count < 0 || count > maxItemSize)
            {
                std::cout << "Некорректный ID или количество\nМаксимальное количество - " << maxItemSize << "\n\n";
                Sleep(1500);
            }
            else
            {
                std::cout << std::left << std::setw(25) << nameArr[id] << "\t" << countArr[id] << "---> " << countArr[id] + count << "\n\n";
                std::cout << "Подтвердить?\n1 - Да\n2 - Нет\nВвод: ";
                Getline(choose);
                if (choose == "1")
                {
                    countArr[id] += count;
                    std::cout << "Товар успешно пополнен!\n";
                    Sleep(1500);
                    system("cls");
                    break;
                }
            }
        }
    }
}

bool IsNumber(const std::string& str)
{
    if (str.size() <= 0 || str.size() >= 10)
    {
        std::cout << "Некорректный ввод!\n";
        std::cout << "Ошибка длины числа!\n";
        Sleep(1500);
        return false;

    }

    for (size_t i = 0; i < str.size(); i++)
    {
        if (std::isdigit(str[i]))
        {
            std::cout << "Некорректный ввод!\n";
            std::cout << "Введённые данные не являются числом!\n";
            Sleep(1500);
            return false;
        }
    }
    return true;
}

void ShowSuperAdminMenu()
{
    std::string choose;
    while (true)
    {
        std::cout << "1 - Начать продажу\n";
        std::cout << "2 - Показать склад\n";
        std::cout << "3 - Пополнить склад\n";
        std::cout << "4 - Списать товар\n";
        std::cout << "5 - Изменить цену\n";
        std::cout << "6 - Редактировать склад\n";
        std::cout << "7 - редактировать персонал\n";
        std::cout << "8 - Отчет о прибыли\n";
        std::cout << "0 - Закрыть смену\n";
        std::cout << "Ввод >> ";
        Getline(choose);
        if (choose == "1")
        {

        }
        else if (choose == "2")
        {
            ShowStorage();
        }
        else if (choose == "3")
        {

        }
        else if (choose == "4")
        {

        }
        else if (choose == "5")
        {

        }
        else if (choose == "6")
        {

        }
        else if (choose == "7")
        {

        }
        else if (choose == "8")
        {

        }
        else if (choose == "0")
        {

        }
        else
        {
            Error();
        }
    }
}

inline void Getline(std::string& str)
{
    getline(std::cin, str);
}

void Error()
{
    std::cout << "Некорректный ввод!\n\n";
    Sleep(1500);
    system("cls");
}