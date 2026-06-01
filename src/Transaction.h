#pragma once
#include <iostream>
#include <chrono>
#include <nlohmann/json.hpp>
#include <fmt/chrono.h>
using json = nlohmann::json;

class Transaction {
    
    friend void to_json(json& j, const Transaction& tr);
    friend void from_json(const json& j, Transaction& tr);

public:
    using Clock = std::chrono::system_clock;
    using time_point = std::chrono::time_point<Clock>;
    
    Transaction() = default;
    Transaction(float amount, bool type, const std::string& comment, int ID = 0);

    int get_ID() const { return m_ID; }
    void set_ID(int ID) {m_ID = ID; }
    const std::string& get_comment() const { return m_comment; }
    void set_comment(const std::string& comment) { m_comment = comment; }
    float get_amount() const { return m_amount; } 
    void set_amount(float amount) { m_amount = amount; }
    bool get_type() const { return m_type; }
    void set_type(bool type) { m_type = type; }
    time_point get_date() const { return m_date; }
    void set_date(std::chrono::time_point<std::chrono::system_clock> date) { m_date = date; }

    std::string GetFormattedDate() const;

    void print() const;

private:
    int m_ID;    
    std::string m_comment;
    float m_amount = 0.0f;
    bool m_type; // income/spend
    time_point m_date;
    

};

