#pragma once
#include <string>
class Fine {
private:
    std::string fineId, paymentStatus;
    double amountDue;
public:
    explicit Fine(const std::string& id = "");
    std::string getFineId() const;
    double getAmountDue() const;
    std::string getPaymentStatus() const;
    static double calculateAmount(int approvedViolationNumber);
    void setAmountDue(double amount);
    void markPaid(bool externalPaymentConfirmed);
};