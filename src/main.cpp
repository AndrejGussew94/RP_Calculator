#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include "imgui.h"
#include "imgui_impl_glfw.h"
#include "imgui_impl_opengl3.h"
#include <iostream>
#include <vector>
#include <string>
#include <ctime>
#include <sstream>
#include <iomanip>
#include <print>
#include <cstdlib>
#include <nlohmann/json.hpp>

using json = nlohmann::json;

struct CarTableRow {
    char name[128] = "Новый объект";
    
    float spent = 0.0f;
    float invested = 0.0f;
    float earned = 0.0f;
};

struct Transaction {
    char comment[128] = "";
    float amount = 0.0f;
    bool type; // income/spend
    std::time_t date; // date

    Transaction(float _amount, bool _type, const char* _comment) {
        amount = _amount;
        type = _type;
        date = std::time(nullptr);
        strncpy_s(comment, _comment, sizeof(comment));
    }

    std::string GetFormattedDate() {
        std::tm bt;
        localtime_s(&bt, &date); 
        
        std::ostringstream oss;
        oss << std::put_time(&bt, "%d.%m.%Y %H:%M");
        return oss.str();
    }

    void from_json(const json& j) {
        j.at("date").get_to(date);
        j.at("category") == "income" ? type = true : type = false;
        j.at("amount").get_to(amount);
        j.at("comment").get_to(comment);
    }

    json to_json() {
        json j = json{{"date", date}, {"category", (type ? "income" : "expense")}, {"amount", amount}, {"comment", comment}};
        return j;
    }
};

void setupCustomStyle() {
    ImGui::StyleColorsDark();
    ImGuiStyle& style = ImGui::GetStyle();
    style.WindowRounding = 8.0f;
    style.FrameRounding = 4.0f;
    style.CellPadding = ImVec2(10, 5);
    style.FramePadding = ImVec2(10.0f, 7.0f);
}

bool inputFloatPlaceholder(const char* id, const char* hint, float* v) {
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

void showCarsCalculator(std::vector<CarTableRow>& rows) {
    static ImGuiTableFlags flags = ImGuiTableFlags_Borders | ImGuiTableFlags_RowBg | ImGuiTableFlags_Resizable | ImGuiTableFlags_Reorderable;
        
        if (ImGui::BeginTable("CarSalesTable", 5, flags)) {
            ImGui::TableSetupColumn("НАЗВАНИЕ");
            ImGui::TableSetupColumn("ПОТРАЧЕНО");
            ImGui::TableSetupColumn("ВЛОЖЕНО");
            ImGui::TableSetupColumn("ЗАРАБОТАНО");
            ImGui::TableSetupColumn("ВЫХЛОП (ПРИБЫЛЬ)");
            ImGui::TableHeadersRow();

            for (int i = 0; i < rows.size(); i++) {
                ImGui::TableNextRow();
                CarTableRow& row = rows[i];

                // Столбец 1: Название
                ImGui::TableSetColumnIndex(0);
                ImGui::PushItemWidth(-FLT_MIN);
                ImGui::InputText(("##name" + std::to_string(i)).c_str(), row.name, IM_ARRAYSIZE(row.name));

                // Столбец 2: Потрачено
                ImGui::TableSetColumnIndex(1);
                ImGui::InputFloat(("##spent" + std::to_string(i)).c_str(), &row.spent, 0, 0, "%.2f");

                // Столбец 3: Вложено
                ImGui::TableSetColumnIndex(2);
                ImGui::InputFloat(("##inv" + std::to_string(i)).c_str(), &row.invested, 0, 0, "%.2f");

                // Столбец 4: Заработано
                ImGui::TableSetColumnIndex(3);
                ImGui::InputFloat(("##earn" + std::to_string(i)).c_str(), &row.earned, 0, 0, "%.2f");

                // Столбец 5: Выхлоп (Расчет)
                ImGui::TableSetColumnIndex(4);
                float profit = row.earned - (row.spent + row.invested);
                
                // Красим текст в зависимости от прибыли
                if (profit > 0) 
                    ImGui::TextColored(ImVec4(0.2f, 1.0f, 0.2f, 1.0f), "+%.2f", profit);
                else if (profit < 0) 
                    ImGui::TextColored(ImVec4(1.0f, 0.2f, 0.2f, 1.0f), "%.2f", profit);
                else 
                    ImGui::Text("0.00");

                ImGui::PopItemWidth();
            }
            
            ImGui::EndTable();
        }
        if (ImGui::Button("Добавить строку")) {
            rows.push_back(CarTableRow());
        }
        ImGui::SameLine();
        if (ImGui::Button("Очистить всё")) {
            rows.clear();
            rows.push_back(CarTableRow());
        }
}

void drawStatBadge(const char* unique_id, const char* label, float value, ImVec4 bgColor) {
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

void showCarCalculator() {
    static std::vector<Transaction> transactions;
    static float inputAmount = 0.0f;
    static char inputComment[128] = "";
    static char searchText[128] = "";

    float totalIncome = 0;
    float totalSpend = 0;
    for (const auto& t : transactions) {
        if (t.type) totalIncome += t.amount;
        else totalSpend += t.amount;
    }
    float netBalance = totalIncome - totalSpend;

    ImGui::BeginChild("CarCalc", ImVec2(0, 0), true);

    ImGui::Columns(2, "InputColumns", false);
    ImGui::SetColumnWidth(0, 600);

    ImGui::PushItemWidth(100);
    // ImGui::InputFloat("##amount", &inputAmount, 0, 0, "%.0f");
    inputFloatPlaceholder("##amount", "0", &inputAmount);
    ImGui::SameLine();
    ImGui::PushItemWidth(250);
    ImGui::InputTextWithHint("##comm", "Комментарий", inputComment, IM_ARRAYSIZE(inputComment));
    ImGui::SameLine();
    
    // Plus button
    ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.26f, 0.59f, 0.16f, 1.0f)); 
    if (ImGui::Button("+##add", ImVec2(100, 30))) {
        if (inputAmount != 0) {
            transactions.emplace_back(inputAmount, true, inputComment);
            inputAmount = 0.0f;
            inputComment[0] = '\0';
        }
    }
    ImGui::PopStyleColor();
    // Minus button
    ImGui::SameLine();
    ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.56f, 0.24f, 0.24f, 1.0f)); 
    if (ImGui::Button("-##spend", ImVec2(100, 30))) {
        if (inputAmount != 0) {
            transactions.emplace_back(inputAmount, false, inputComment);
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
    drawStatBadge("##net", "ПРИБЫЛЬ", netBalance, ImVec4(0.24f, 0.51f, 0.25f, 1.0f));

    ImGui::Spacing();
    ImGui::Separator();
    ImGui::Spacing();
    
    ImGui::PopStyleVar();

    ImGui::Spacing();

    // TRANSACTIONS
    if (ImGui::BeginTable("TransTable", 3, ImGuiTableFlags_NoBordersInBody)) {
        ImGui::TableSetupColumn("Деньги", ImGuiTableColumnFlags_WidthFixed, 100.0f);
        ImGui::TableSetupColumn("Комментарий", ImGuiTableColumnFlags_WidthStretch);
        ImGui::TableSetupColumn("Дата", ImGuiTableColumnFlags_WidthFixed, 150.0f);
        ImGui::TableHeadersRow();

        for (int i = (int)transactions.size() - 1; i >= 0; i--) {
            auto& t = transactions[i];

            if (strlen(searchText) > 0 && strstr(t.comment, searchText) == nullptr)
                continue;

            ImGui::TableNextRow(ImGuiTableRowFlags_None, 30.0f);
            
            ImGui::TableSetColumnIndex(0);
            ImVec4 color = t.type ? ImVec4(0.4f, 0.8f, 0.4f, 1.0f) : ImVec4(0.8f, 0.4f, 0.4f, 1.0f);
            
            ImVec2 p = ImGui::GetCursorScreenPos();
            ImGui::GetWindowDrawList()->AddRectFilled(ImVec2(p.x, p.y + 2), ImVec2(p.x + 3, p.y + 25), ImGui::ColorConvertFloat4ToU32(color), 10.0f);
            
            ImGui::SetCursorPosX(ImGui::GetCursorPosX() + 10);
            ImGui::Text(t.type ? "$ %.0f" : "$ %.0f", t.amount);

            ImGui::TableSetColumnIndex(1);
            ImGui::TextUnformatted(t.comment);

            ImGui::TableSetColumnIndex(2);
            ImGui::TextDisabled("%s", t.GetFormattedDate().c_str());
        }
        ImGui::EndTable();
    }

    std::println("TRANSACTIONS JSONS:");
    for (auto& trans : transactions) {
        std::println("JSON: %s", trans.to_json().dump(4));
    }

    ImGui::EndChild();
}

GLFWwindow* initWindow(int width, int height, const char* name) {
    if (!glfwInit()) {
        std::println("Error. Failed to initialize GLFW.");
        return nullptr;
    }
    
    GLFWwindow* window = glfwCreateWindow(width, height, name, NULL, NULL);\
    if (!window) {
        std::println("Error. Failed to create window.");
        return nullptr;
    }

    glfwMakeContextCurrent(window);
    glfwSwapInterval(1);

    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
        std::println("Error. Failed to initialize GLAD.");
        return nullptr;
    }

    return window;
}

void initIMGUI(GLFWwindow* window) {
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGui_ImplGlfw_InitForOpenGL(window, true);
    ImGui_ImplOpenGL3_Init("#version 130");
    setupCustomStyle();

    ImGuiIO& io = ImGui::GetIO();
    ImFont* font = io.Fonts->AddFontFromFileTTF("C:\\Windows\\Fonts\\arial.ttf", 18.0f, NULL, io.Fonts->GetGlyphRangesCyrillic());

    if (font == NULL) {
        std::println("Failed to load font. The program will use the default font.");
    }
}

void startFrame() {
    ImGui_ImplOpenGL3_NewFrame();
    ImGui_ImplGlfw_NewFrame();
    ImGui::NewFrame();
}

void endFrame(GLFWwindow* window) {
    ImGui::Render();
    int display_w, display_h;
    glfwGetFramebufferSize(window, &display_w, &display_h);
    glViewport(0, 0, display_w, display_h);
    glClearColor(0.1f, 0.1f, 0.12f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT);
    
    ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
    glfwSwapBuffers(window);
}

void renderMainUI(GLFWwindow* window, std::vector<CarTableRow>& rows) {
    ImGui::SetNextWindowPos(ImVec2(0, 0));
    ImGui::SetNextWindowSize(ImGui::GetIO().DisplaySize);
    ImGui::Begin("Spreadsheet", nullptr, ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_NoMove);

    ImGui::Text("RP Calculator");
    ImGui::Separator();
    ImGui::Spacing();

    if (ImGui::BeginTabBar("MainTabs")) 
    {
        // Car sells tab
        if (ImGui::BeginTabItem("Калькульятор машин")) 
        {
            showCarCalculator();
            ImGui::EndTabItem();
        }
        // Cars tab
        if (ImGui::BeginTabItem("Продажа машин")) 
        {
            showCarsCalculator(rows);
            ImGui::EndTabItem();
        }
        // Settings
        if (ImGui::BeginTabItem("Настройки")) 
        {
            ImGui::Text("Версия: 1.0.0");
            if (ImGui::Button("Выход")) glfwSetWindowShouldClose(window, true);
            ImGui::EndTabItem();
        }
        ImGui::EndTabBar();
    }
    
    ImGui::End();
}

int main() {
    GLFWwindow* window = initWindow(1280, 720, "RP Calculator v1.0");
    if (!window) return 1;
    
    initIMGUI(window);
    
    std::vector<CarTableRow> rows;
    rows.push_back(CarTableRow());

    while (!glfwWindowShouldClose(window)) {
        glfwPollEvents();

        startFrame();
        renderMainUI(window, rows);
        endFrame(window);
    }

    ImGui_ImplOpenGL3_Shutdown();
    ImGui_ImplGlfw_Shutdown();
    ImGui::DestroyContext();
    glfwDestroyWindow(window);
    glfwTerminate();

    return 0;
}