# Imports required packages
library(EnvStats)
library(ggplot2)

# ************************************************
# Question 1 *************************************
# ************************************************

# Adds the data
data <- c(170, 167, 174, 179, 179,
          156, 163, 156, 187, 156,
          183, 179, 174, 179, 170,
          156, 187, 179, 183, 174,
          187, 167, 159, 170, 179)




# -------------------------------------------------
# Part (a): Seven Steps Hypothesis Test (μ > 170)
# -------------------------------------------------
cat("\nPart (a) - Seven Steps of Hypothesis Testing\n")
cat("Step 1: Null and Alternative Hypotheses\n")
cat("H0: μ ≤ 170\n")
cat("Ha: μ > 170\n")

# Perform one-sided t-test
t_test_result <- t.test(data, mu = 170, alternative = "greater")

cat("\nStep 2: Test Statistic\n")
cat("Uses t-statistic as population SD unknown\n")

# Calculates basic stats
n <- length(data)
x_bar <- mean(data)
s <- sd(data)
t_stat <- t_test_result$statistic

cat("\nStep 3: Significance Level\n")
cat("α = 0.05 (conventional)\n")

# Calculates critical value for decision rule
cat("\nStep 4: Decision Rule\n")
critical_value <- qt(0.95, df = n-1)
cat("Reject H0 if t > ", round(critical_value, 4), "\n")

# Displays test statistics
cat("\nStep 5: Calculations\n")
cat("Sample mean =", round(x_bar, 4), "\n")
cat("Sample standard deviation =", round(s, 4), "\n")
cat("t-statistic =", round(t_stat, 4), "\n")

# Shows p-value and makes decision
cat("\nStep 6: Decision\n")
p_value <- t_test_result$p.value
cat("p-value =", round(p_value, 4), "\n")

cat("\nStep 7: Conclusion\n")
if(p_value < 0.05) {
    cat("Reject H0. There is sufficient evidence to support the engineer's claim.\n")
} else {
    cat("Fail to reject H0. There is insufficient evidence to support the engineer's claim.\n")
}




# -------------------------------------------------
# Part (b): Calculates Type I Error probability for X̄ > 174 test
# -------------------------------------------------
cat("\nPart (b) - P(Type I Error) for new test\n")
alpha_new <- pnorm(174,
                   mean = 170,
                   sd = s/sqrt(n),
                   lower.tail = FALSE)
cat("α (P(Type I Error)) =", round(alpha_new, 4), "\n")





# -------------------------------------------------
# Part (c): Calculates Type II Error probability at μ = 172
# -------------------------------------------------
cat("\nPart (c) - P(Type II Error) when μ = 172\n")
beta_172 <- pnorm(174,
                  mean = 172,
                  sd = s/sqrt(n),
                  lower.tail = TRUE)
cat("β(172) =", round(beta_172, 4), "\n")





# -------------------------------------------------
# Part (d): Calculates α and β(172) for original t-test
# -------------------------------------------------
cat("\nPart (d) - α and β(172) for original t-test\n")
alpha_t <- 0.05  
critical_x <- 170 + qt(1-alpha_t, df=n-1) * s/sqrt(n)

# Calculate power for t-test
t_test_power <- power.t.test(n = n,
                             delta = 172-170,
                             sd = s,
                             sig.level = 0.05,
                             type = "one.sample",
                             alternative = "one.sided")
beta_t_172 <- 1 - t_test_power$power
cat("α =", alpha_t, "\n")
cat("β(172) =", round(beta_t_172, 4), "\n")





# -------------------------------------------------
# Part (e): Generates power curves for comparison
# -------------------------------------------------
cat("\nPart (e) - Power Curves\n")
mu_range <- seq(169, 175, by=0.1)

# Initializes empty data frame for power values
power_df <- data.frame(
  mu = numeric(),
  power = numeric(),
  test = character()
)

# Calculates power for both tests across μ range
for (mu in mu_range) {
  # Calculate t-test power
  power_t <- power.t.test(n = n,
                          delta = mu-170,
                          sd = s,
                          sig.level = 0.05,
                          type = "one.sample",
                          alternative = "one.sided")$power
  
  # Calculates X̄ > 174 test power
  power_x <- pnorm(174,
                   mean = mu,
                   sd = s/sqrt(n),
                   lower.tail = FALSE)
  
  # Stores results
  power_df <- rbind(power_df,
                    data.frame(mu = c(mu, mu),
                               power = c(power_t, power_x),
                               test = c("t-test", "X̄ > 174 test")))
}

# Creates comparison plot for power curves
power_plot <- ggplot(power_df, aes(x = mu, y = power, color = test)) +
  geom_line() +
  labs(title = "Power Curves Comparison",
       x = "μ",
       y = "Power",
       color = "Test") +
  theme_minimal() +
  geom_vline(xintercept = 170, linetype = "dashed", alpha = 0.5) +
  geom_hline(yintercept = 0.05, linetype = "dashed", alpha = 0.5)

# Save plot to PDF
pdf("power_curves.pdf")
print(power_plot)
dev.off()




# ************************************************
# Question 2 *************************************
# ************************************************

# Imports data
seedling_data <- c(11.5, 11.8, 15.7, 16.1, 14.1, 10.5,
                  15.2, 19.0, 12.8, 12.4, 19.2, 13.5,
                  16.5, 13.5, 14.4, 16.7, 10.9, 13.0,
                  15.1, 17.1, 13.3, 12.4, 8.50, 14.3,
                  12.9, 11.1, 15.0, 13.3, 15.8, 13.5,
                  9.30, 12.2, 10.3)

# -------------------------------------------------
# Part (a): Seven Steps Hypothesis Test (μ < 15.7)
# -------------------------------------------------
cat("\nPart (a) - Seven Steps of Hypothesis Testing\n")
cat("Step 1: Null and Alternative Hypotheses\n")
cat("H0: μ ≥ 15.7\n")
cat("Ha: μ < 15.7\n")

# Performs one-sided t-test
t_test_result2 <- t.test(seedling_data, mu = 15.7, alternative = "less")

cat("\nStep 2: Test Statistic\n")
cat("Using t-statistic because population standard deviation is unknown\n")

# Calculates basic stats
n2 <- length(seedling_data)
x_bar2 <- mean(seedling_data)
s2 <- sd(seedling_data)
t_stat2 <- t_test_result2$statistic

cat("\nStep 3: Significance Level\n")
cat("α = 0.05 (conventional)\n")

# Calculates critical value for decision rule
cat("\nStep 4: Decision Rule\n")
critical_value2 <- qt(0.05, df = n2-1)
cat("Reject H0 if t < ", round(critical_value2, 4), "\n")

# Displays test stats
cat("\nStep 5: Calculations\n")
cat("Sample mean =", round(x_bar2, 4), "\n")
cat("Sample standard deviation =", round(s2, 4), "\n")
cat("t-statistic =", round(t_stat2, 4), "\n")

# Shows p-value and makes decision
cat("\nStep 6: Decision\n")
p_value2 <- t_test_result2$p.value
cat("p-value =", round(p_value2, 4), "\n")

cat("\nStep 7: Conclusion\n")
if(p_value2 < 0.05) {
    cat("Reject H0. There is sufficient evidence to conclude that the mean height is less than 15.7 cm.\n")
} else {
    cat("Fail to reject H0. There is insufficient evidence to conclude that the mean height is less than 15.7 cm.\n")
}




# -------------------------------------------------
# Part (b): Generate power curve for n = 33
# -------------------------------------------------
cat("\nPart (b) - Power Curve for n = 33\n")
mu_range2 <- seq(14, 17, by = 0.1)

# Calculates power across μ range for n = 33
power_values_33 <- sapply(mu_range2, function(mu) {
    power.t.test(n = 33,
                 delta = 15.7 - mu,
                 sd = s2,
                 sig.level = 0.05,
                 type = "one.sample",
                 alternative = "one.sided")$power
})




# -------------------------------------------------
# Part (c): Compare power curves for different sample sizes
# -------------------------------------------------
cat("\nPart (c) - Power Curves Comparison\n")

# Calculates power for n = 20 and n = 40
power_values_20 <- sapply(mu_range2, function(mu) {
    power.t.test(n = 20,
                 delta = 15.7 - mu,
                 sd = s2,
                 sig.level = 0.05,
                 type = "one.sample",
                 alternative = "one.sided")$power
})

power_values_40 <- sapply(mu_range2, function(mu) {
    power.t.test(n = 40,
                 delta = 15.7 - mu,
                 sd = s2,
                 sig.level = 0.05,
                 type = "one.sample",
                 alternative = "one.sided")$power
})

# Creates data frame for plotting
power_df2 <- data.frame(
    mu = rep(mu_range2, 3),
    power = c(power_values_20, power_values_33, power_values_40),
    sample_size = factor(rep(c("n = 20", "n = 33", "n = 40"), 
                            each = length(mu_range2)))
)

# Creates comparison plot for power curves
power_plot2 <- ggplot(power_df2, aes(x = mu, y = power, color = sample_size)) +
    geom_line() +
    labs(title = "Power Curves Comparison for Different Sample Sizes",
         x = "μ",
         y = "Power",
         color = "Sample Size") +
    theme_minimal() +
    geom_vline(xintercept = 15.7, linetype = "dashed", alpha = 0.5) +
    geom_hline(yintercept = 0.05, linetype = "dashed", alpha = 0.5)

# Saves plot
pdf("power_curves_q2.pdf")
print(power_plot2)
dev.off()