#include "anova.h"
#include <algorithm>
#include <cmath>

AnovaCalculator::AnovaCalculator() {}

void AnovaCalculator::addGroup(const std::vector<double>& group) {
    if (!group.empty()) {
        groups.push_back(group);
    }
}

void AnovaCalculator::clear() {
    groups.clear();
}

double AnovaCalculator::calculateMean(const std::vector<double>& data) const {
    if (data.empty()) return 0.0;
    return std::accumulate(data.begin(), data.end(), 0.0) / data.size();
}

double AnovaCalculator::calculateStdDev(const std::vector<double>& data) const {
    if (data.size() < 2) return 0.0;
    double mean = calculateMean(data);
    double sum_sq = 0.0;
    for (double val : data) {
        sum_sq += (val - mean) * (val - mean);
    }
    return std::sqrt(sum_sq / (data.size() - 1));
}

double AnovaCalculator::calculateF(double ms_between, double ms_within) const {
    if (ms_within == 0.0) return 0.0;
    return ms_between / ms_within;
}

double AnovaCalculator::calculatePValue(double f_stat, int df1, int df2) const {
    // Approximation using incomplete beta function
    // For more accuracy, consider using a statistical library
    if (df1 <= 0 || df2 <= 0) return 1.0;
    
    double x = (df1 * f_stat) / (df1 * f_stat + df2);
    double beta = incompleteBeta(df1 / 2.0, df2 / 2.0, x);
    
    return 1.0 - beta;
}

double AnovaCalculator::incompleteBeta(double a, double b, double x) const {
    // Simplified incomplete beta function
    // For production, use a proper statistical library like GSL
    if (x <= 0.0) return 0.0;
    if (x >= 1.0) return 1.0;
    
    // Use regularized incomplete beta approximation
    double front = std::exp(a * std::log(x) + b * std::log(1.0 - x));
    
    // Continued fraction approximation (simplified)
    double result = 0.0;
    for (int i = 0; i < 100; i++) {
        double d = (i + 1) * (b - i - 1) * x / ((a + 2.0 * i + 1.0) * (a + 2.0 * i + 2.0));
        result += d;
        if (std::abs(d) < 1e-10) break;
    }
    
    return front * result / a;
}

AnovaResult AnovaCalculator::calculate() {
    AnovaResult result;
    result.is_valid = false;
    
    // Validate input
    if (groups.size() < 2) {
        result.message = "Need at least 2 groups";
        return result;
    }
    
    for (const auto& group : groups) {
        if (group.empty()) {
            result.message = "All groups must have data";
            return result;
        }
    }
    
    int total_n = 0;
    double grand_sum = 0.0;
    std::vector<double> group_means;
    std::vector<int> group_sizes;
    
    // Calculate group means and total
    for (const auto& group : groups) {
        double mean = calculateMean(group);
        group_means.push_back(mean);
        group_sizes.push_back(group.size());
        total_n += group.size();
        
        for (double val : group) {
            grand_sum += val;
        }
    }
    
    result.grand_mean = grand_sum / total_n;
    
    // Calculate Sum of Squares Between (SSB)
    result.ss_between = 0.0;
    for (size_t i = 0; i < groups.size(); ++i) {
        double diff = group_means[i] - result.grand_mean;
        result.ss_between += group_sizes[i] * diff * diff;
    }
    
    // Calculate Sum of Squares Within (SSW)
    result.ss_within = 0.0;
    for (size_t i = 0; i < groups.size(); ++i) {
        for (double val : groups[i]) {
            double diff = val - group_means[i];
            result.ss_within += diff * diff;
        }
    }
    
    // Calculate degrees of freedom
    result.df_between = groups.size() - 1;
    result.df_within = total_n - groups.size();
    
    // Calculate mean squares
    result.ms_between = result.ss_between / result.df_between;
    result.ms_within = result.ss_within / result.df_within;
    
    // Calculate F-statistic
    result.f_statistic = calculateF(result.ms_between, result.ms_within);
    
    // Calculate p-value
    result.p_value = calculatePValue(result.f_statistic, result.df_between, result.df_within);
    
    result.is_valid = true;
    result.message = "Calculation successful";
    
    return result;
}

const std::vector<std::vector<double>>& AnovaCalculator::getGroups() const {
    return groups;
}

double AnovaCalculator::getGroupMean(size_t groupIndex) const {
    if (groupIndex >= groups.size() || groups[groupIndex].empty()) {
        return 0.0;
    }
    return calculateMean(groups[groupIndex]);
}

double AnovaCalculator::getGroupStdDev(size_t groupIndex) const {
    if (groupIndex >= groups.size()) {
        return 0.0;
    }
    return calculateStdDev(groups[groupIndex]);
}

size_t AnovaCalculator::getGroupSize(size_t groupIndex) const {
    if (groupIndex >= groups.size()) {
        return 0;
    }
    return groups[groupIndex].size();
}