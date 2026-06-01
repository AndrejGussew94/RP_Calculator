#include "GUITransaction.h"
#include <format>
#include <chrono>
#include <fstream>
#include "portable-file-dialogs.h"


void test_date() {
    std::chrono::day day_1(5);
    std::chrono::day day_2(4);

    if (day_1 > day_2) std::cout << "day_1 > day_2" << std::endl;
    else if (day_1 < day_2) std::cout << "day_1 < day_2" << std::endl;
    else std::cout << "They are equal!" << std::endl;
    
    std::vector<std::chrono::day> day_list;
}

void create_date_1() {
    std::tm day_1 {
        0,
        0,
        0,
        32,
        02,
        2026 - 1900,
    };
    std::cout << std::chrono::system_clock::from_time_t(std::mktime(&day_1)) << std::endl; 
}

void create_date_2(){
    using namespace std::chrono;
    std::vector<year_month_day> dates = {
        2026y / April / 10,
        2026y / April / 15,
        2026y / April / 26,
        2026y / April / 5,
        2026y / April / 20
    };

    std::sort(dates.begin(), dates.end());

    for (const auto& d : dates) {
        std::cout << std::format("{:%d %B %Y}\n", d);
    }

    std::vector<std::chrono::system_clock::time_point> time_points;
    for (auto &date : dates) {
        time_points.push_back(sys_days(date));
    }

    for (auto &tp : time_points) {
        std::cout << tp << std::endl;
    }
}

// void only_week_ago() {
//     using namespace std::chrono;
    
//     // Создаем вектор дат
//     std::vector<year_month_day> dates = {
//         2026y / April / 10,
//         2026y / April / 15,
//         2026y / April / 26,
//         2026y / April / 5,
//         2026y / April / 20,
//         2026y / April / 12,
//         2026y / April / 8
//     };
    
//     // Целевая дата (можно передать как параметр)
//     year_month_day target_date = 2026y / April / 15; // например, 15 апреля 2026
    
//     // Преобразуем целевую дату в time_point
//     auto target_tp = sys_days(target_date);
    
//     // Вычисляем дату неделю назад
//     auto week_ago_tp = target_tp - days(7);
    
//     // Преобразуем обратно в year_month_day для наглядности
//     year_month_day week_ago_date = week_ago_tp;
    
//     std::cout << "Период: с " << std::format("{:%d.%m.%Y}", week_ago_date) 
//               << " по " << std::format("{:%d.%m.%Y}", target_date) << "\n\n";
    
//     // Фильтруем даты за последнюю неделю
//     std::vector<year_month_day> last_week_dates;
    
//     for (const auto& date : dates) {
//         auto date_tp = sys_days(date);
//         if (date_tp >= week_ago_tp && date_tp <= target_tp) {
//             last_week_dates.push_back(date);
//         }
//     }
    
//     // Сортируем отфильтрованные даты
//     std::sort(last_week_dates.begin(), last_week_dates.end());
    
//     // Выводим результат
//     std::cout << "Даты за последнюю неделю (всего " << last_week_dates.size() << "):\n";
//     for (const auto& d : last_week_dates) {
//         std::cout << std::format("{:%d.%m.%Y} ({:%A})\n", d, d);
//     }
// }

// std::vector<year_month_day> get_last_week_from_now(
//     const std::vector<year_month_day>& dates
// ) {
//     using namespace std::chrono;
    
//     // Получаем текущую дату
//     auto now = system_clock::now();
//     auto today = floor<days>(now);
//     year_month_day current_date(today);
    
//     return get_last_week_dates(dates, current_date);
//}

void test_notify()
{
    // Notification
    pfd::notify("Important Notification",
                "This is ' a message, pay \" attention \\ to it!",
                pfd::icon::info);

}

void test_message()
{
    // Message box with nice message
    auto m = pfd::message("Personal Message",
                          "You are an amazing person, don’t let anyone make you think otherwise.",
                          pfd::choice::yes_no_cancel,
                          pfd::icon::warning);

    // Optional: do something while waiting for user action
    for (int i = 0; i < 10 && !m.ready(10000); ++i)
        std::cout << "Waited 1 second for user input...\n";

    // Do something according to the selected button
    switch (m.result())
    {
        case pfd::button::yes: std::cout << "User agreed.\n"; break;
        case pfd::button::no: std::cout << "User disagreed.\n"; break;
        case pfd::button::cancel: std::cout << "User freaked out.\n"; break;
        default: break; // Should not happen
    }
}

void test_select_folder()
{
    // Directory selection
    auto dir = pfd::select_folder("Select any directory", pfd::path::home()).result();
    std::cout << "Selected dir: " << dir << "\n";
}

void test_open_file()
{
    // File open
    auto f = pfd::open_file("Choose files to read", pfd::path::home(),
                            { "Text Files (.txt .text)", "*.txt *.text",
                              "All Files", "*" },
                            pfd::opt::multiselect);
    std::cout << "Selected files:";
    for (auto const &name : f.result())
        std::cout << " " + name;
    std::cout << "\n";
}

void test_save_file()
{
    // File save
    auto f = pfd::save_file("Choose file to save",
                            pfd::path::home() + pfd::path::separator() + "readme.txt",
                            { "Text Files (.txt .text)", "*.txt *.text" },
                            pfd::opt::force_overwrite);
    std::cout << "Selected file: " << f.result() << "\n";
    std::ofstream of(f.result());
}

// Unused function that just tests the whole API
void test_api()
{
    // pfd::settings
    pfd::settings::verbose(true);
    pfd::settings::rescan();

    // pfd::notify
    pfd::notify("", "");
    pfd::notify("", "", pfd::icon::info);
    pfd::notify("", "", pfd::icon::warning);
    pfd::notify("", "", pfd::icon::error);
    pfd::notify("", "", pfd::icon::question);

    pfd::notify a("", "");
    (void)a.ready();
    (void)a.ready(42);

    // pfd::message
    pfd::message("", "");
    pfd::message("", "", pfd::choice::ok);
    pfd::message("", "", pfd::choice::ok_cancel);
    pfd::message("", "", pfd::choice::yes_no);
    pfd::message("", "", pfd::choice::yes_no_cancel);
    pfd::message("", "", pfd::choice::retry_cancel);
    pfd::message("", "", pfd::choice::abort_retry_ignore);
    pfd::message("", "", pfd::choice::ok, pfd::icon::info);
    pfd::message("", "", pfd::choice::ok, pfd::icon::warning);
    pfd::message("", "", pfd::choice::ok, pfd::icon::error);
    pfd::message("", "", pfd::choice::ok, pfd::icon::question);

    pfd::message b("", "");
    (void)b.ready();
    (void)b.ready(42);
    (void)b.result();
}

int main() {
    
    GUITransaction gui(1280, 720, "RP Calculator v1.0");
    gui.run();
    //test_date();
    //create_date_1();
    //create_date_2();

    //only_week_ago();


    //test_notify();
    //test_message();
    //test_save_file();
    // auto selection = pfd::open_file("File: ").result();
    // if (!selection.empty())
    // std::cout << "User selected file " << selection[0] << "\n";
    //  std::ifstream infile(selection[0]);
    // json j = json::parse(infile);
    // std::cout << j.dump(4) << std::endl;



    


    
}