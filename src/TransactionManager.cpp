#include "TransactionManager.h"

std::vector<Transaction>::const_iterator TransactionManager::get_transaction(int ID) const {
    auto it = std::find_if(m_transactions.begin(), m_transactions.end(), [ID](const Transaction& tr) {
        return tr.get_ID() == ID;
    });
    if (it != m_transactions.end()) return it;
    throw std::out_of_range("This ID is not exist! Try another!"); // change on more effectively way
}

const std::vector<Transaction>& TransactionManager::get_all() const {
    return m_transactions;
}

void TransactionManager::add_transaction(float amount, bool type, const std::string& comment) {
    m_transactions.emplace_back(amount, type, comment, ++m_nextID);
}
void TransactionManager::add_transaction(Transaction transaction) { // issue, maybe useless
    transaction.set_ID(++m_nextID);
    m_transactions.push_back(transaction);
}
void TransactionManager::remove(int ID) {
    auto it = std::find_if(m_transactions.begin(), m_transactions.end(),
        [ID](const Transaction& tr) {
            return tr.get_ID() == ID;
        });

    if (it != m_transactions.end()) {
        m_transactions.erase(it);
    }
}
void TransactionManager::sort() {}

void TransactionManager::print() const {
    for(const auto& n : m_transactions) n.print();
}

void TransactionManager::clear() {
    m_transactions.clear();
}