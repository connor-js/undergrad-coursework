# Loads necessary package
library(EnvStats)

### Question 1
# Generates power analysis for t-test
power.t.test(n = 13, delta = 5.66, sd = 1, alternative = "one.sided")

# Plots the PDF of a t-distribution with 12 degrees of freedom
curve(dt(x, df = 12), from = -4, to = 10, xlab = "t-value", ylab = "Density", main = "t-Distribution with 12 df")
abline(v = 5.66, col = "red", lwd = 2)

### Question 2a
# Loads and processes copper dataset
data("EPA.09.Ex.16.4.copper.df")
copper_data <- EPA.09.Ex.16.4.copper.df
bg_data <- subset(copper_data, Well.type == "Background")

### Question 2b
# Compares copper concentrations between wells using t-test
cat("Two-sample t-test (Well 1 vs Well 2):\n")
t_test_result <- t.test(Copper.ppb ~ Well, data = bg_data)
print(t_test_result)

### Question 2c
# Compares copper concentrations between wells using Wilcoxon test
cat("\nWilcoxon rank-sum test (Well 1 vs Well 2):\n")
wilcox_result <- wilcox.test(Copper.ppb ~ Well, data = bg_data)
print(wilcox_result)

### Question 3
# Age data analysis for diabetes diagnosis
male_age   <- c(19, 22, 16, 29, 24)
female_age <- c(20, 11, 17, 12)

# Performs t-test comparison
cat("Two-sample t-test for difference in mean age (male vs female):\n")
t_age <- t.test(male_age, female_age)
print(t_age)

# Performs Wilcoxon test comparison
cat("\nWilcoxon rank-sum test for difference in median age (male vs female):\n")
w_age <- wilcox.test(male_age, female_age)
print(w_age)