#pragma once
#include "Transaction.h"

class TransactionManager {
public:

    std::vector<Transaction>::const_iterator get_transaction(int ID) const;
    const std::vector<Transaction>& get_all() const;

    void add_transaction(float amount, bool type, const std::string& comment);
    void add_transaction(Transaction transaction);
    void remove(int ID);
    void sort();
    void print() const;
    void clear();

private:
    std::vector<Transaction> m_transactions;
    int m_nextID = 0;

};