#include "Transaction.h"


Transaction::Transaction(float amount, bool type, const std::string& comment, int ID)
    : m_amount(amount), m_type(type), m_comment(comment), m_ID(ID), m_date(Clock::now()) {}


std::string Transaction::GetFormattedDate() const {

    // auto local_time = std::chrono::zoned_time{std::chrono::current_zone(), m_date};
    // std::string format_date = fmt::format("{:%d.%m.%Y %H:%M}\n", local_time.get_local_time());
    // return format_date;

    auto time_t = std::chrono::system_clock::to_time_t(m_date);
    char buffer[80];
    std::strftime(buffer, sizeof(buffer), "%d.%m.%Y %H:%M", std::localtime(&time_t));
    return std::string(buffer);

}

void Transaction::print() const {
    std::cout << "ID: " << get_ID() << " amount: " << get_amount() << " type: " << get_type() << " comment: " << get_comment() << " date: " << GetFormattedDate() << std::endl;
}


void to_json(json& j, const Transaction& tr) {
    
    auto seconds = std::chrono::duration_cast<std::chrono::seconds>(tr.get_date().time_since_epoch()).count();
    
    j = json{{"ID", tr.m_ID}, {"amount", tr.m_amount}, {"operation", tr.m_type}, {"comment", tr.m_comment}, {"date", seconds}}; //fmt::format("{:%FT%T%Ez}", tr.m_date)}};
}

void from_json(const json& j, Transaction& tr) {
    // j.at("ID").get_to(tr.m_ID);
    // j.at("amount").get_to(tr.m_amount);
    // j.at("operation").get_to(tr.m_type);
    // j.at("comment").get_to(tr.m_comment);
    // std::string dateStr;
    // j.at("date").get_to(dateStr);
    // std::istringstream iss(dateStr);
    // std::chrono::sys_time<std::chrono::minutes> tp;
    // iss >> std::chrono::parse("%%FT%T%Ez", tp);
    // tr.m_date = tp;

    tr.set_ID(j.at("ID").get<int>());
    tr.set_amount(j.at("amount").get<float>());
    tr.set_type(j.at("operation").get<bool>());
    tr.set_comment(j.at("comment").get<std::string>());
    
    long long seconds = j.at("date").get<long long>();   // читаем как число
    auto time_point = std::chrono::system_clock::from_time_t(static_cast<std::time_t>(seconds));
    tr.set_date(time_point);
}