#include "Fine.h"
Fine::Fine(const std::string& id) : fineId(id), paymentStatus("Unpaid"), amountDue(0) {}
std::string Fine::getFineId() const { return fineId; }
double Fine::getAmountDue() const { return amountDue; }
std::string Fine::getPaymentStatus() const { return paymentStatus; }
double Fine::calculateAmount(int n) {
    if (n <= 1) return 100.0;
    if (n == 2) return 200.0;
    return 300.0;
}
void Fine::setAmountDue(double amount) { if (amount >= 0) amountDue = amount; }
void Fine::markPaid(bool confirmed) {
    if (confirmed && amountDue > 0) paymentStatus = "Paid";
}