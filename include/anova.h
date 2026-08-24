#ifndef ANOVA_H
#define ANOVA_H

#include <vector>
#include <cmath>
#include <numeric>

struct AnovaResult {
    double f_statistic;
    double p_value;
    double grand_mean;
    double ss_between;
    double ss_within;
    double ms_between;
    double ms_within;
    int df_between;
    int df_within;
    bool is_valid;
    std::string message;
};

class AnovaCalculator {
public:
    AnovaCalculator();
    
    // Add data group
    void addGroup(const std::vector<double>& group);
    
    // Clear all groups
    void clear();
    
    // Calculate ANOVA
    AnovaResult calculate();
    
    // Get groups
    const std::vector<std::vector<double>>& getGroups() const;
    
    // Get group statistics
    double getGroupMean(size_t groupIndex) const;
    double getGroupStdDev(size_t groupIndex) const;
    size_t getGroupSize(size_t groupIndex) const;

private:
    std::vector<std::vector<double>> groups;
    
    // Helper functions
    double calculateMean(const std::vector<double>& data) const;
    double calculateStdDev(const std::vector<double>& data) const;
    double calculateF(double ms_between, double ms_within) const;
    double calculatePValue(double f_stat, int df1, int df2) const;
    double incompleteBeta(double a, double b, double x) const;
};

#endif // ANOVA_H