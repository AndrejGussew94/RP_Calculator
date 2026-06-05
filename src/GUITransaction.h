#pragma once

#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include "imgui.h"
#include "imgui_impl_glfw.h"
#include "imgui_impl_opengl3.h"

#include <nlohmann/json.hpp>
#include <memory>
#include <vector>
#include <string>
#include "portable-file-dialogs.h"

#include "TransactionManager.h"
#include "Transaction.h"


using json = nlohmann::json;

struct DateRange {
    std::chrono::system_clock::time_point start;
    std::chrono::system_clock::time_point end;
    bool active = false;
};

class GUITransaction {
public:
    GUITransaction(int width, int height, const char* title);
    ~GUITransaction();

    void run();

private:
    // Core
    void initWindow();
    void initImGui();
    void shutdown();

    void updateWindowTitle();

    // Frame lifecycle
    void beginFrame();
    void endFrame();

    // UI
    void drawStatBadge(const char* unique_id, const char* label, float value, ImVec4 bgColor);
    bool inputFloatPlaceholder(const char* id, const char* hint, float* v);
    void renderMainUI();
    void renderAddTransaction();
    //void renderTransactionList();
    void renderFilterButtons();

    // JSON
    void saveToJson(const std::string& file);
    void loadFromJson(const std::string& file);

    // DataWork
    enum FilterType {
        FILTER_ALL_TIME,
        FILTER_TODAY,
        FILTER_WEEK,
        FILTER_MONTH,
        FILTER_CUSTOM_RANGE
    };

    bool isDateInRange(const std::chrono::system_clock::time_point& date, 
        const std::chrono::system_clock::time_point& start,
        const std::chrono::system_clock::time_point& end);
    
    std::vector<Transaction> getFilteredTransactions();
    

private:
    GLFWwindow* m_window = nullptr;
    int m_width;
    int m_height;
    const char* m_title;
    std::string opened_file;

    TransactionManager m_manager;

    // UI state
    float m_inputAmount = 0.0f;
    bool m_inputType = true; // true = income
    char m_inputComment[256] = "";
    
    bool m_is_new_file = true;
    bool m_unsavedChanges = false;   
    bool m_showExitDialog = false;   
    void showExitDialog(); 

    // Filter state
    FilterType m_currentFilter = FILTER_ALL_TIME;
    DateRange m_customRange;
    bool m_showDatePicker = false;
    std::string m_startDateStr;
    std::string m_endDateStr;

    static GUITransaction* s_currentInstance;
    static void glfwCloseCallback(GLFWwindow* window);
    bool m_pendingClose = false;

    const std::string get_save_path();
    const std::string get_load_path();
    std::string m_current_file_path;

    
};