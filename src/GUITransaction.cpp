#include <fstream>
#include "GUITransaction.h"
#include "Font.h"

GUITransaction* GUITransaction::s_currentInstance = nullptr;

// GUITransaction::GUITransaction(int width, int height, const char* title,
//     std::shared_ptr<TransactionManager> manager)
// : m_width(width), m_height(height), m_title(title), m_manager(manager) {
// initWindow();
// initImGui();
// loadFromJson("transactions.json");
// m_unsavedChanges = false; 
// }

GUITransaction::GUITransaction(int width, int height, const char* title)
    : m_width(width), m_height(height), m_title(title) {
    s_currentInstance = this; 
    initWindow();
    initImGui(); 
    // add more logic to opened file (all scenario)
    std::ifstream last_file("opened_file.txt");
    if (last_file.is_open()) {
        std::getline(last_file, opened_file);
        if (!opened_file.empty()) {
            loadFromJson(opened_file);
            m_is_new_file = false;
            m_current_file_path = opened_file;
        }
    }
    
    m_unsavedChanges = false; 
    updateWindowTitle();
    glfwSetWindowCloseCallback(m_window, glfwCloseCallback);
}

GUITransaction::~GUITransaction() {
    std::ofstream of("opened_file.txt"); 
    of << m_current_file_path;  // Сохраняем путь к текущему файлу
    shutdown();
}

// Вспомогательная функция для конвертации time_point в строку
std::string timePointToString(const std::chrono::system_clock::time_point& tp) {
    std::time_t tt = std::chrono::system_clock::to_time_t(tp);
    std::tm* ptm = std::localtime(&tt);
    char buffer[32];
    std::strftime(buffer, 32, "%Y-%m-%d", ptm);
    return std::string(buffer);
}

// Вспомогательная функция для конвертации строки в time_point
std::chrono::system_clock::time_point stringToTimePoint(const std::string& dateStr) {
    std::tm tm = {};
    std::istringstream ss(dateStr);
    ss >> std::get_time(&tm, "%Y-%m-%d");
    std::time_t tt = std::mktime(&tm);
    return std::chrono::system_clock::from_time_t(tt);
}

// Функция для получения начала дня
std::chrono::system_clock::time_point getStartOfDay(const std::chrono::system_clock::time_point& tp) {
    std::time_t tt = std::chrono::system_clock::to_time_t(tp);
    std::tm* ptm = std::localtime(&tt);
    ptm->tm_hour = 0;
    ptm->tm_min = 0;
    ptm->tm_sec = 0;
    return std::chrono::system_clock::from_time_t(std::mktime(ptm));
}

// Функция для получения конца дня
std::chrono::system_clock::time_point getEndOfDay(const std::chrono::system_clock::time_point& tp) {
    std::time_t tt = std::chrono::system_clock::to_time_t(tp);
    std::tm* ptm = std::localtime(&tt);
    ptm->tm_hour = 23;
    ptm->tm_min = 59;
    ptm->tm_sec = 59;
    return std::chrono::system_clock::from_time_t(std::mktime(ptm));
}

void GUITransaction::glfwCloseCallback(GLFWwindow* window) {
    if (s_currentInstance) {
        s_currentInstance->m_pendingClose = true;
        glfwSetWindowShouldClose(window, GLFW_FALSE);
    }
}

void GUITransaction::run() {
    while (!glfwWindowShouldClose(m_window)) {
        glfwPollEvents();

        if (m_pendingClose) {
            m_showExitDialog = true;
            m_pendingClose = false;
        }

        beginFrame();
        renderMainUI();
        endFrame();
    }
}

void GUITransaction::initWindow() {
    glfwInit();
    m_window = glfwCreateWindow(m_width, m_height, m_title, nullptr, nullptr);
    glfwMakeContextCurrent(m_window);
    gladLoadGL();
}

void GUITransaction::initImGui() {
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGui_ImplGlfw_InitForOpenGL(m_window, true);
    ImGui_ImplOpenGL3_Init("#version 330");
    ImGui::StyleColorsDark();
    ImGuiStyle& style = ImGui::GetStyle();
    style.WindowRounding = 8.0f;
    style.FrameRounding = 4.0f;
    style.CellPadding = ImVec2(10, 5);
    style.FramePadding = ImVec2(10.0f, 7.0f);
    
    ImGuiIO& io = ImGui::GetIO();
    ImFontConfig font_cfg;
    font_cfg.FontDataOwnedByAtlas = false;
    io.Fonts->AddFontFromMemoryTTF(font, font_size, 18.0f, &font_cfg, io.Fonts->GetGlyphRangesCyrillic());
}

void GUITransaction::shutdown() {
    ImGui_ImplOpenGL3_Shutdown();
    ImGui_ImplGlfw_Shutdown();
    ImGui::DestroyContext();

    glfwDestroyWindow(m_window);
    glfwTerminate();
}

void GUITransaction::beginFrame() {
    ImGui_ImplOpenGL3_NewFrame();
    ImGui_ImplGlfw_NewFrame();
    ImGui::NewFrame();
}

void GUITransaction::endFrame() {
    ImGui::Render();
    int display_w, display_h;
    glfwGetFramebufferSize(m_window, &display_w, &display_h);
    glViewport(0, 0, display_w, display_h);
    glClear(GL_COLOR_BUFFER_BIT);
    ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
    glfwSwapBuffers(m_window);
}

void GUITransaction::updateWindowTitle() {
    std::string title;
    
    if (m_unsavedChanges) {
        title = "* RP Calculator";
    } else {
        title = "RP Calculator";
    }
    
    // Добавляем имя файла, если он есть
    if (!m_current_file_path.empty()) {
        // Извлекаем только имя файла без пути
        size_t lastSlash = m_current_file_path.find_last_of("/\\");
        std::string fileName = (lastSlash != std::string::npos) 
            ? m_current_file_path.substr(lastSlash + 1) 
            : m_current_file_path;
        title += " - " + fileName;
    }
    
    glfwSetWindowTitle(m_window, title.c_str());
}

bool GUITransaction::isDateInRange(const std::chrono::system_clock::time_point& date,
    const std::chrono::system_clock::time_point& start,
    const std::chrono::system_clock::time_point& end) {
return date >= start && date <= end;
}

std::vector<Transaction> GUITransaction::getFilteredTransactions() {
    auto now = std::chrono::system_clock::now();
    auto& allTransactions = m_manager.get_all();
    std::vector<Transaction> filtered;
    
    switch (m_currentFilter) {
        case FILTER_ALL_TIME:
            return allTransactions;
            
        case FILTER_TODAY: {
            auto todayStart = getStartOfDay(now);
            auto todayEnd = getEndOfDay(now);
            for (const auto& t : allTransactions) {
                if (isDateInRange(t.get_date(), todayStart, todayEnd)) {
                    filtered.push_back(t);
                }
            }
            break;
        }
        
        case FILTER_WEEK: {
            auto weekStart = getStartOfDay(now - std::chrono::hours(24 * 7));
            auto weekEnd = getEndOfDay(now);
            for (const auto& t : allTransactions) {
                if (isDateInRange(t.get_date(), weekStart, weekEnd)) {
                    filtered.push_back(t);
                }
            }
            break;
        }
        
        case FILTER_MONTH: {
            auto monthStart = getStartOfDay(now - std::chrono::hours(24 * 30));
            auto monthEnd = getEndOfDay(now);
            for (const auto& t : allTransactions) {
                if (isDateInRange(t.get_date(), monthStart, monthEnd)) {
                    filtered.push_back(t);
                }
            }
            break;
        }
        
        case FILTER_CUSTOM_RANGE:
            if (m_customRange.active) {
                for (const auto& t : allTransactions) {
                    if (isDateInRange(t.get_date(), m_customRange.start, m_customRange.end)) {
                        filtered.push_back(t);
                    }
                }
            } else {
                return allTransactions;
            }
            break;
    }
    
    return filtered;
}

void GUITransaction::renderFilterButtons() {
    ImGui::Text("Фильтр по дате:");
    ImGui::Spacing();
    
    auto getButtonColor = [](bool isActive) -> ImVec4 {
        if (isActive) return ImVec4(0.2f, 0.5f, 0.9f, 1.0f);
        return ImVec4(0.3f, 0.3f, 0.3f, 0.8f);
    };
    
    // Кнопка "ВСЕ ВРЕМЯ"
    ImGui::PushStyleColor(ImGuiCol_Button, getButtonColor(m_currentFilter == FILTER_ALL_TIME));
    if (ImGui::Button("ВСЕ ВРЕМЯ", ImVec2(100, 30))) {
        m_currentFilter = FILTER_ALL_TIME;
        m_customRange.active = false;
    }
    ImGui::PopStyleColor();
    ImGui::SameLine();
    
    // Кнопка "СЕГОДНЯ"
    ImGui::PushStyleColor(ImGuiCol_Button, getButtonColor(m_currentFilter == FILTER_TODAY));
    if (ImGui::Button("СЕГОДНЯ", ImVec2(100, 30))) {
        m_currentFilter = FILTER_TODAY;
        m_customRange.active = false;
    }
    ImGui::PopStyleColor();
    ImGui::SameLine();
    
    // Кнопка "НЕДЕЛЯ"
    ImGui::PushStyleColor(ImGuiCol_Button, getButtonColor(m_currentFilter == FILTER_WEEK));
    if (ImGui::Button("НЕДЕЛЯ", ImVec2(100, 30))) {
        m_currentFilter = FILTER_WEEK;
        m_customRange.active = false;
    }
    ImGui::PopStyleColor();
    ImGui::SameLine();
    
    // Кнопка "МЕСЯЦ"
    ImGui::PushStyleColor(ImGuiCol_Button, getButtonColor(m_currentFilter == FILTER_MONTH));
    if (ImGui::Button("МЕСЯЦ", ImVec2(100, 30))) {
        m_currentFilter = FILTER_MONTH;
        m_customRange.active = false;
    }
    ImGui::PopStyleColor();
    ImGui::SameLine();
    
    // Кнопка выбора периода с отображением выбранных дат
    std::string buttonText = "ВЫБРАТЬ ПЕРИОД";
    if (m_currentFilter == FILTER_CUSTOM_RANGE && m_customRange.active) {
        std::string startStr = timePointToString(m_customRange.start);
        std::string endStr = timePointToString(m_customRange.end);
        buttonText = startStr + " / " + endStr;
    }
    
    ImGui::PushStyleColor(ImGuiCol_Button, getButtonColor(m_currentFilter == FILTER_CUSTOM_RANGE));
    if (ImGui::Button(buttonText.c_str(), ImVec2(200, 30))) {
        m_showDatePicker = !m_showDatePicker;
    }
    ImGui::PopStyleColor();
    
    // Отдельное окно выбора дат, которое появляется рядом с кнопкой
    if (m_showDatePicker) {
        // Получаем позицию кнопки
        ImVec2 buttonPos = ImGui::GetItemRectMin();
        ImVec2 buttonSize = ImGui::GetItemRectSize();
        
        // Устанавливаем позицию окна справа от кнопки
        ImGui::SetNextWindowPos(ImVec2(buttonPos.x + buttonSize.x + 5, buttonPos.y), ImGuiCond_Always);
        ImGui::SetNextWindowSize(ImVec2(330, 0));
        
        // Создаем всплывающее окно
        if (ImGui::Begin("##DatePicker", &m_showDatePicker, 
            ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_NoResize | 
            ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_AlwaysAutoResize)) {
            
            static char startDateBuf[32] = "";
            static char endDateBuf[32] = "";
            
            static bool initialized = false;
            if (!initialized && m_customRange.active) {
                std::string startStr = timePointToString(m_customRange.start);
                std::string endStr = timePointToString(m_customRange.end);
                strcpy(startDateBuf, startStr.c_str());
                strcpy(endDateBuf, endStr.c_str());
                initialized = true;
            } else if (!initialized) {
                // Устанавливаем текущую дату как значение по умолчанию
                auto now = std::chrono::system_clock::now();
                std::string defaultDate = timePointToString(now);
                strcpy(startDateBuf, defaultDate.c_str());
                strcpy(endDateBuf, defaultDate.c_str());
                initialized = true;
            }
            
            ImGui::Text("Выберите период:");
            ImGui::Spacing();
            
            // Поле для даты начала
            ImGui::AlignTextToFramePadding(); 
            ImGui::Text("Дата начала:");
            ImGui::SameLine();
            ImGui::SetNextItemWidth(150);
            ImGui::InputText("##start_date", startDateBuf, sizeof(startDateBuf));
            
            // Подсказка формата
            if (ImGui::IsItemHovered()) {
                ImGui::BeginTooltip();
                ImGui::Text("Формат: ГГГГ-ММ-ДД (например: 2024-01-15)");
                ImGui::EndTooltip();
            }
            
            ImGui::Spacing();
            
            // Поле для даты окончания
            ImGui::AlignTextToFramePadding();
            ImGui::Text("Дата окончания:");
            ImGui::SameLine();
            ImGui::SetNextItemWidth(150);
            ImGui::InputText("##end_date", endDateBuf, sizeof(endDateBuf));
            
            if (ImGui::IsItemHovered()) {
                ImGui::BeginTooltip();
                ImGui::Text("Формат: ГГГГ-ММ-ДД (например: 2024-06-01)");
                ImGui::EndTooltip();
            }
            
            ImGui::Spacing();
            ImGui::Separator();
            ImGui::Spacing();
            
            // Быстрые кнопки
            if (ImGui::Button("Сегодня", ImVec2(90, 30))) {
                auto now = std::chrono::system_clock::now();
                std::string today = timePointToString(now);
                strcpy(startDateBuf, today.c_str());
                strcpy(endDateBuf, today.c_str());
            }
            ImGui::SameLine();
            
            if (ImGui::Button("Эта неделя", ImVec2(100, 30))) {
                auto now = std::chrono::system_clock::now();
                auto weekStart = now - std::chrono::hours(24 * 7);
                std::string startStr = timePointToString(weekStart);
                std::string endStr = timePointToString(now);
                strcpy(startDateBuf, startStr.c_str());
                strcpy(endDateBuf, endStr.c_str());
            }
            ImGui::SameLine();
            
            if (ImGui::Button("Этот месяц", ImVec2(100, 30))) {
                auto now = std::chrono::system_clock::now();
                auto monthStart = now - std::chrono::hours(24 * 30);
                std::string startStr = timePointToString(monthStart);
                std::string endStr = timePointToString(now);
                strcpy(startDateBuf, startStr.c_str());
                strcpy(endDateBuf, endStr.c_str());
            }
            
            ImGui::Spacing();
            ImGui::Separator();
            ImGui::Spacing();
            
            // Кнопки действий
            if (ImGui::Button("Применить", ImVec2(120, 30))) {
                try {
                    m_customRange.start = stringToTimePoint(startDateBuf);
                    m_customRange.end = getEndOfDay(stringToTimePoint(endDateBuf));
                    
                    // Проверяем, что дата начала не больше даты окончания
                    if (m_customRange.start <= m_customRange.end) {
                        m_customRange.active = true;
                        m_currentFilter = FILTER_CUSTOM_RANGE;
                        m_showDatePicker = false;
                        initialized = false;
                    } else {
                        ImGui::OpenPopup("Ошибка дат");
                    }
                } catch (...) {
                    ImGui::OpenPopup("Ошибка формата");
                }
            }
            ImGui::SameLine();
            
            if (ImGui::Button("Отмена", ImVec2(120, 30))) {
                m_showDatePicker = false;
                initialized = false;
            }
            
            // Обработка ошибок
            if (ImGui::BeginPopupModal("Ошибка дат", NULL, ImGuiWindowFlags_AlwaysAutoResize)) {
                ImGui::Text("Дата начала не может быть больше даты окончания!");
                if (ImGui::Button("OK", ImVec2(80, 0))) {
                    ImGui::CloseCurrentPopup();
                }
                ImGui::EndPopup();
            }
            
            if (ImGui::BeginPopupModal("Ошибка формата", NULL, ImGuiWindowFlags_AlwaysAutoResize)) {
                ImGui::Text("Неверный формат даты!");
                ImGui::Text("Используйте формат: ГГГГ-ММ-ДД");
                if (ImGui::Button("OK", ImVec2(80, 0))) {
                    ImGui::CloseCurrentPopup();
                }
                ImGui::EndPopup();
            }
            
            ImGui::End();
        }
    }
    
    ImGui::Separator();
    ImGui::Spacing();
}

void GUITransaction::renderMainUI() {
    ImGui::SetNextWindowPos(ImVec2(0, 0));
    ImGui::SetNextWindowSize(ImGui::GetIO().DisplaySize);
    bool is_open = true;
    if (ImGui::Begin("Калькулятор Машин", nullptr, ImGuiWindowFlags_NoCollapse)) {

        // Кнопки Save и Load в интерфейсе
        if (!m_current_file_path.empty()) {
            ImGui::TextDisabled("Текущий файл: %s", m_current_file_path.c_str());
        } else {
            ImGui::TextDisabled("Новый файл (не сохранен)");
        }
        
        ImGui::Spacing();
        
        // Кнопки Save и Load в интерфейсе
        ImGui::BeginGroup();
        
        // Кнопка Save (Сохранить в текущий файл)
        ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.2f, 0.6f, 0.2f, 1.0f));
        ImGui::PushStyleColor(ImGuiCol_ButtonHovered, ImVec4(0.3f, 0.7f, 0.3f, 1.0f));
        if (ImGui::Button("Сохранить", ImVec2(120, 35))) {
            if (m_is_new_file || m_current_file_path.empty()) {
                // Если это новый файл, запрашиваем путь
                std::string new_path = get_save_path();
                if (!new_path.empty()) {
                    m_current_file_path = new_path;
                    m_is_new_file = false;
                    saveToJson(m_current_file_path);
                    opened_file = m_current_file_path;
                }
            } else {
                // Сохраняем в существующий файл
                saveToJson(m_current_file_path);
            }
            updateWindowTitle();
            m_unsavedChanges = false;
        }
        ImGui::PopStyleColor(2);
        
        ImGui::SameLine();

        // Кнопка Save as (Сохранить как)
        ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.2f, 0.6f, 0.2f, 1.0f));
        ImGui::PushStyleColor(ImGuiCol_ButtonHovered, ImVec4(0.3f, 0.7f, 0.3f, 1.0f));
        if (ImGui::Button("Сохранить как...", ImVec2(120, 35))) {
            std::string new_path = get_save_path();
            if (!new_path.empty()) {
                m_current_file_path = new_path;
                m_is_new_file = false;
                saveToJson(m_current_file_path);
                opened_file = m_current_file_path;
                m_unsavedChanges = false;
                updateWindowTitle();
            }
        }
        ImGui::PopStyleColor(2);
        
        ImGui::SameLine();
        
        // Кнопка Load
        ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.4f, 0.4f, 0.8f, 1.0f));
        ImGui::PushStyleColor(ImGuiCol_ButtonHovered, ImVec4(0.5f, 0.5f, 0.9f, 1.0f));
        if (ImGui::Button("Загрузить", ImVec2(120, 35))) {
            opened_file = get_load_path();
            if (!opened_file.empty()) {
                loadFromJson(opened_file);
                m_current_file_path = opened_file;
                m_is_new_file = false;
                m_unsavedChanges = false;
                updateWindowTitle();
            }
        }
        ImGui::PopStyleColor(2);
        
        ImGui::EndGroup();
        
        ImGui::Separator();
        ImGui::Spacing();
        
        renderAddTransaction();
        
        if (m_showExitDialog) {
            showExitDialog();
        }
    }

    ImGui::End();
}


void GUITransaction::showExitDialog() {
    ImVec2 center = ImGui::GetMainViewport()->GetCenter();
    ImGui::SetNextWindowPos(center, ImGuiCond_Appearing, ImVec2(0.5f, 0.5f));

    if (m_unsavedChanges) ImGui::OpenPopup("Сохранить изменения?");
    else {ImGui::OpenPopup("Выйти?");}

    if (ImGui::BeginPopupModal("Сохранить изменения?", NULL, ImGuiWindowFlags_AlwaysAutoResize)) {
        ImGui::Text("У вас есть несохранённые изменения.");
        ImGui::Text("Сохранить перед выходом?");
    
    if (ImGui::Button("Сохранить", ImVec2(120, 0))) {
        if (m_is_new_file || m_current_file_path.empty()) {
            std::string new_path = get_save_path();
        if (!new_path.empty()) {
            m_current_file_path = new_path;
            m_is_new_file = false;
            saveToJson(m_current_file_path);
            opened_file = m_current_file_path;
        }
} else {
    saveToJson(m_current_file_path);
}
            // updateWindowTitle() вызовется внутри saveToJson()
        glfwSetWindowShouldClose(m_window, true);
        m_showExitDialog = false;
        ImGui::CloseCurrentPopup();
    }
    ImGui::SameLine();
    if (ImGui::Button("Не сохранять", ImVec2(120, 0))) {
        glfwSetWindowShouldClose(m_window, true);
        m_showExitDialog = false;
        ImGui::CloseCurrentPopup();
    }
        ImGui::SameLine();
        if (ImGui::Button("Отмена", ImVec2(120, 0))) {
            m_showExitDialog = false;
            ImGui::CloseCurrentPopup();
        }
        ImGui::EndPopup();
    }
    
    if (ImGui::BeginPopupModal ("Выйти?", NULL, ImGuiWindowFlags_AlwaysAutoResize)) {
        if (ImGui::Button("Выход", ImVec2(120, 0))) {
            glfwSetWindowShouldClose(m_window, true);
            m_showExitDialog = false;
            ImGui::CloseCurrentPopup();
        }
        ImGui::SameLine();
        if (ImGui::Button("Отмена", ImVec2(120, 0))) {
            m_showExitDialog = false;
            ImGui::CloseCurrentPopup();
        }
        ImGui::EndPopup();
    }
}

void GUITransaction::drawStatBadge(const char* unique_id, const char* label, float value, ImVec4 bgColor) {
    ImDrawList* draw_list = ImGui::GetWindowDrawList();
    
    char buf[64];
    if (value >= 0) snprintf(buf, sizeof(buf), "$ %.0f", value);
    else snprintf(buf, sizeof(buf), "$ -%.0f", std::abs(value));

    ImVec2 textSize = ImGui::CalcTextSize(buf);
    float h_pad = 12.0f; 
    float v_pad = 6.0f;
    ImVec2 badgeSize = ImVec2(textSize.x + h_pad * 2, textSize.y + v_pad * 2);

    ImVec2 pos = ImGui::GetCursorScreenPos();

    ImGui::Dummy(badgeSize);

    draw_list->AddRectFilled(pos, {pos.x + badgeSize.x, pos.y + badgeSize.y}, 
                             ImGui::ColorConvertFloat4ToU32(bgColor), 6.0f);
    
    draw_list->AddText({pos.x + h_pad, pos.y + v_pad}, IM_COL32(255, 255, 255, 255), buf);

    if (ImGui::IsItemHovered()) {
        ImGui::BeginTooltip();
        ImGui::Text("%s", label);
        ImGui::EndTooltip();
    }
}

bool GUITransaction::inputFloatPlaceholder(const char* id, const char* hint, float* v) {
    char buf[32];
    
    if (*v == 0.0f) {
        buf[0] = '\0';
    } else {
        snprintf(buf, sizeof(buf), "%.0f", *v);
    }

    if (ImGui::InputTextWithHint(id, hint, buf, sizeof(buf), ImGuiInputTextFlags_CharsDecimal)) {
        
        if (buf[0] == '\0' || (buf[0] == '-' && buf[1] == '\0') || (buf[0] == '+' && buf[1] == '\0')) {
            *v = 0.0f; 
            return true;
        }

        *v = (float)atof(buf);
        return true;
    }
    return false;
}

void GUITransaction::renderAddTransaction() {

    static float inputAmount = 0.0f;
    static char inputComment[128] = "";
    static char searchText[128] = "";

    auto filteredTransactions = getFilteredTransactions();

    float totalIncome = 0;
    float totalSpend = 0;
    for (const auto& t : filteredTransactions) {
        if (t.get_type()) totalIncome += t.get_amount();
        else totalSpend += t.get_amount();
    }
    float netBalance = totalIncome - totalSpend;

    ImGui::BeginChild("CarCalc", ImVec2(0, 0), true);

    renderFilterButtons();
   
    ImGui::Columns(2, "InputColumns", false);
    ImGui::SetColumnWidth(0, 600);
    ImGui::PushItemWidth(100);
    ImGui::InputFloat("##amount", &inputAmount, 0, 0, "%.0f");
    //inputFloatPlaceholder("##amount", "0", &inputAmount);
    ImGui::SameLine();
    ImGui::PushItemWidth(250);
    ImGui::InputTextWithHint("##comm", "Комментарий", inputComment, IM_ARRAYSIZE(inputComment));
    ImGui::SameLine();
    
    // Plus button
    ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.26f, 0.59f, 0.16f, 1.0f)); 
    if (ImGui::Button("+##add", ImVec2(100, 30))) {
        if (inputAmount != 0) {
            m_manager.add_transaction(inputAmount, true, inputComment);
            std::cout << "Transaction added!" << std::endl; // for test
            m_unsavedChanges = true;
            updateWindowTitle();
            inputAmount = 0.0f;
            inputComment[0] = '\0';
        }
    }
    ImGui::PopStyleColor();
    ImGui::SameLine();
    
    ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.56f, 0.24f, 0.24f, 1.0f)); 
    if (ImGui::Button("-##spend", ImVec2(100, 30))) {
        if (inputAmount != 0) {
            m_manager.add_transaction(inputAmount, false, inputComment);
            m_unsavedChanges = true;
            updateWindowTitle();
            inputAmount = 0.0f;
            inputComment[0] = '\0';
        }
    }
    
    ImGui::PopStyleColor();
    ImGui::NextColumn();
    // SEARCH
    ImGui::PushItemWidth(-1);
    ImGui::InputTextWithHint("##search", "Поиск...", searchText, IM_ARRAYSIZE(searchText));
    ImGui::PopItemWidth();
    ImGui::Columns(1);

    ImGui::Spacing();
    ImGui::Separator();
    ImGui::Spacing();

    // STATS
    ImGui::PushStyleVar(ImGuiStyleVar_FrameRounding, 5.0f);
    
    drawStatBadge("##inc", "ДОХОД", totalIncome, ImVec4(0.27f, 0.44f, 0.22f, 1.0f));
    ImGui::SameLine();
    drawStatBadge("##exp", "ТРАТЫ", totalSpend, ImVec4(0.56f, 0.24f, 0.24f, 1.0f));
    ImGui::SameLine();
    if (netBalance > 0 ) {
        drawStatBadge("##net", "ПРИБЫЛЬ", netBalance, ImVec4(0.24f, 0.51f, 0.25f, 1.0f));
    }
    if (netBalance < 0) {
        drawStatBadge("##net", "ПРИБЫЛЬ", netBalance, ImVec4(0.56f, 0.24f, 0.24f, 1.0f));
    }

    ImGui::Spacing();
    ImGui::Separator();
    ImGui::Spacing();
    
    ImGui::PopStyleVar();

    ImGui::Spacing();

    // TRANSACTIONS
    if (ImGui::BeginTable("TransTable", 4, ImGuiTableFlags_NoBordersInBody)) {
        ImGui::TableSetupColumn("Деньги", ImGuiTableColumnFlags_WidthFixed, 100.0f);
        ImGui::TableSetupColumn("Комментарий", ImGuiTableColumnFlags_WidthStretch);
        ImGui::TableSetupColumn("Дата", ImGuiTableColumnFlags_WidthFixed, 150.0f);
        ImGui::TableSetupColumn(" ", ImGuiTableColumnFlags_WidthFixed, 75.0f);
        ImGui::TableHeadersRow();

        for (int i = (int)filteredTransactions.size() - 1; i >= 0; i--) {
            auto& t = filteredTransactions[i];

            if (strlen(searchText) > 0 && strstr(t.get_comment().c_str(), searchText) == nullptr)
                continue;

            ImGui::TableNextRow(ImGuiTableRowFlags_None, 30.0f);
            
            ImGui::TableSetColumnIndex(0);
            ImVec4 color = t.get_type() ? ImVec4(0.4f, 0.8f, 0.4f, 1.0f) : ImVec4(0.8f, 0.4f, 0.4f, 1.0f);
            
            ImVec2 p = ImGui::GetCursorScreenPos();
            // Transaction colour
            ImGui::GetWindowDrawList()->AddRectFilled(ImVec2(p.x, p.y + 8), ImVec2(p.x + 3, p.y + 25), ImGui::ColorConvertFloat4ToU32(color), 10.0f);
            
            ImGui::SetCursorPosX(ImGui::GetCursorPosX() + 10);
            ImGui::AlignTextToFramePadding();
            ImGui::Text(t.get_type() ? "$ %.0f" : "$ %.0f", t.get_amount());

            ImGui::TableSetColumnIndex(1);
            
            ImGui::TextUnformatted(t.get_comment().c_str());
            ImGui::TableSetColumnIndex(2);
            ImGui::TextDisabled("%s", t.GetFormattedDate().c_str());

            ImGui::TableSetColumnIndex(3);
            std::string btnId = "Delete##" + std::to_string(t.get_ID());
            if (ImGui::Button(btnId.c_str())) {
                try {
                    m_manager.remove(t.get_ID());
                    updateWindowTitle();
                    m_unsavedChanges = true;
                } catch (...) {
                }
            }
        }

        ImGui::EndTable();
    }

    json j = m_manager.get_all();

    ImGui::EndChild();
}

void GUITransaction::saveToJson(const std::string& file) {
    json j;

    // Direct conversion using nlohmann::json (requires to_json for Transaction)
    j["transactions"] = m_manager.get_all();

    std::ofstream out(file);
    if (out.is_open()) {
        out << j.dump(4);
        m_unsavedChanges = false;
        updateWindowTitle(); 
    }
}

void GUITransaction::loadFromJson(const std::string& file) {
    
    std::ifstream in(file);
    if (!in.is_open()) return;
    m_manager.clear();
    json j;
    in >> j;
    if (j.contains("transactions")) {
        auto transactions = j["transactions"].get<std::vector<Transaction>>();
        for (const auto& t : transactions) {
            m_manager.add_transaction(t);
        }
        m_unsavedChanges = false;
        m_current_file_path = file;  // Сохраняем путь к загруженному файлу
        m_is_new_file = false;
        updateWindowTitle();
    }
}

const std::string GUITransaction::get_save_path() {
    auto f = pfd::save_file("Select a file: ").result();
    return f;
}

const std::string GUITransaction::get_load_path() {
    auto f = pfd::open_file("Select a file").result();
    return f[0];
}