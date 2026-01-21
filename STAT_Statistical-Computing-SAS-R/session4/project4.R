# Defines variables and sets seed to make reproducible
set.seed(123)
sample_size <- 30
simulations <- 10000
null_hypothesis_mean <- 20
alpha <- 0.05




# PART 1) TYPE 1 ERROR RATE
# simulates type 1 error for sd 5
p_values_1_5 <- numeric(simulations)
for (i in 1:simulations) {
  sample_data <- rnorm(sample_size, mean = 20, sd = 5)
  p_values_1_5[i] <- t.test(sample_data, mu = null_hypothesis_mean)$p.value
}
error_rate_5 <- mean(p_values_1_5 < alpha)

# simulates type 1 error for sd 20
p_values_1_20 <- numeric(simulations)
for (i in 1:simulations) {
  sample_data <- rnorm(sample_size, mean = 20, sd = 20)
  p_values_1_20[i] <- t.test(sample_data, mu = null_hypothesis_mean)$p.value
}
error_rate_20 <- mean(p_values_1_20 < alpha)

# simulates type 1 error for sd 100
p_values_1_100 <- numeric(simulations)
for (i in 1:simulations) {
  sample_data <- rnorm(sample_size, mean = 20, sd = 100)
  p_values_1_100[i] <- t.test(sample_data, mu = null_hypothesis_mean)$p.value
}
error_rate_100 <- mean(p_values_1_100 < alpha)

# prints type 1 error results
cat("Type 1 Error Rates (sd=5, sd=20, sd=100):", error_rate_5, error_rate_20, error_rate_100, "\n")






# PART 2) POWER
# simulates power for sd 5
p_values_2_5 <- numeric(simulations)
for (i in 1:simulations) {
  sample_data <- rnorm(sample_size, mean = 25, sd = 5)
  p_values_2_5[i] <- t.test(sample_data, mu = null_hypothesis_mean)$p.value
}
power_5 <- mean(p_values_2_5 < alpha)

# simulates power for sd 20
p_values_2_20 <- numeric(simulations)
for (i in 1:simulations) {
  sample_data <- rnorm(sample_size, mean = 25, sd = 20)
  p_values_2_20[i] <- t.test(sample_data, mu = null_hypothesis_mean)$p.value
}
power_20 <- mean(p_values_2_20 < alpha)

# simulates power for sd 100
p_values_2_100 <- numeric(simulations)
for (i in 1:simulations) {
  sample_data <- rnorm(sample_size, mean = 25, sd = 100)
  p_values_2_100[i] <- t.test(sample_data, mu = null_hypothesis_mean)$p.value
}
power_100 <- mean(p_values_2_100 < alpha)

# prints power results
cat("Power (sd=5, sd=20, sd=100):", power_5, power_20, power_100)
