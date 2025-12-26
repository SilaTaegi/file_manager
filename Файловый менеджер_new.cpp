#include <iostream>
#include <vector>
#include <string>
#include <filesystem>

namespace fs = std::filesystem;
using namespace std;

struct FileData {
    fs::path path;
    uintmax_t size;
};

int main() {
    setlocale(LC_ALL, "ru");

    while (true) {
        system("cls");
        string path_str;
        cout << "\n==========================================" << endl;
        cout << "ФАЙЛОВЫЙ ПОМОЩНИК" << endl;
        cout << "Введите путь к папке (или 'exit' для выхода): ";
        getline(cin, path_str);

        if (path_str == "exit") break;

        if (!fs::exists(path_str)) {
            cout << "Путь не найден!" << endl;
            continue;
        }

        vector<FileData> large_files;
        vector<FileData> archives;
        vector<FileData> all_found;

        // 1. Сначала ищем файлы двойной категории и спрашиваем об удалении
        for (const auto& entry : fs::directory_iterator(path_str)) {
            if (fs::is_regular_file(entry)) {
                FileData fd;
                fd.path = entry.path();
                fd.size = fs::file_size(entry);

                bool is_large = fd.size > 100 * 1024 * 1024;
                string ext = fd.path.extension().string();
                bool is_archive = (ext == ".zip" || ext == ".rar" || ext == ".7z" || ext == ".tar");

                // Если попал в обе категории одновременно
                if (is_large && is_archive) {
                    cout << "\n[!] НАЙДЕН БОЛЬШОЙ АРХИВ: " << fd.path.filename() << endl;
                    cout << "Объем: " << fd.size / 1024 / 1024 << " МБ" << endl;
                    cout << "Удалить его сейчас? (y/n): ";
                    char ch; cin >> ch;
                    if (ch == 'y' || ch == 'Y') {
                        fs::remove(fd.path);
                        cout << "Удалено." << endl;
                        continue; // Файл удален, не добавляем в списки
                    }
                }

                // Распределяем по спискам (если файл не был удален выше)
                if (is_large) large_files.push_back(fd);
                if (is_archive) archives.push_back(fd);
                all_found.push_back(fd);
            }
        }

        // 2. Вывод 1-й категории (Большие)
        cout << "\n--- КАТЕГОРИЯ 1: БОЛЬШИЕ ФАЙЛЫ (>100 МБ) ---" << endl;
        if (large_files.empty()) cout << "Пусто" << endl;
        for (const auto& f : large_files) {
            if (fs::exists(f.path)) cout << f.path.filename() << " (" << f.size / 1024 / 1024 << " МБ)" << endl;
        }

        // 3. Вывод 2-й категории (Архивы)
        cout << "\n--- КАТЕГОРИЯ 2: АРХИВЫ ---" << endl;
        if (archives.empty()) cout << "Пусто" << endl;
        for (const auto& f : archives) {
            if (fs::exists(f.path)) cout << f.path.filename() << endl;
        }

        // 4. Сортировка всех файлов по убыванию объема (пузырек)
        for (size_t i = 0; i < all_found.size(); i++) {
            for (size_t j = 0; j < all_found.size() - 1; j++) {
                if (all_found[j].size < all_found[j + 1].size) {
                    FileData temp = all_found[j];
                    all_found[j] = all_found[j + 1];
                    all_found[j + 1] = temp;
                }
            }
        }

        // 5. Итоговый список для удаления
        int choice = -1;
        while (choice != 0) {
            cout << "\n--- КАТЕГОРИЯ 3: ВСЕ ФАЙЛЫ (ПО УБЫВАНИЮ ОБЪЕМА) ---" << endl;
            for (size_t i = 0; i < all_found.size(); i++) {
                if (fs::exists(all_found[i].path)) {
                    cout << i + 1 << ". " << all_found[i].path.filename()
                        << " [" << all_found[i].size / 1024 / 1024 << " МБ]" << endl;
                }
            }
            cout << "\nВведите номер файла для удаления (0 - сменить папку): ";
            cin >> choice;

            if (choice > 0 && choice <= (int)all_found.size()) {
                if (fs::remove(all_found[choice - 1].path)) {
                    cout << "Файл удален." << endl;
                }
            }
        }
        cin.ignore();
    }

    return 0;
}