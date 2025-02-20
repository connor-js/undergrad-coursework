# PART A **********************************************************
# *****************************************************************
# Defines variables
p <- 0.65
n <- 10
mean_binom <- n * p
sd_binom <- sqrt(n * p * (1 - p))

# Computes CDF for Binomial distribution
x_vals <- 0:n
cdf_binom <- pbinom(x_vals, size = n, prob = p)

# Compute CDF for approximating Normal distribution
cdf_norm <- pnorm(x_vals, mean = mean_binom, sd = sd_binom)

# Plots CDFs
plot(x_vals, cdf_binom, type = "s", col = "blue", lwd = 2,
     main = "CDF: Binomial (blue) vs Normal Approximation (red)",
     xlab = "x", ylab = "CDF")
lines(x_vals, cdf_norm, col = "red", lwd = 2, lty = 2)
legend("bottomright", legend = c("Binomial CDF", "Normal CDF"),
       col = c("blue", "red"), lwd = 2, lty = c(1, 2))

# Outputs mean and standard deviation
print(paste("Mean =", mean_binom, "and SD =", sd_binom))









# PART B **********************************************************
# *****************************************************************

# Defines variables
p <- 0.65
n <- 50
mean_binom <- n * p
sd_binom <- sqrt(n * p * (1 - p))

# Computes CDF for Binomial distribution
x_vals <- 0:n
cdf_binom <- pbinom(x_vals, size = n, prob = p)

# Compute CDF for approximating Normal distribution
cdf_norm <- pnorm(x_vals, mean = mean_binom, sd = sd_binom)

# Plots CDFs
plot(x_vals, cdf_binom, type = "s", col = "blue", lwd = 2,
     main = "CDF: Binomial (blue) vs Normal Approximation (red) for n=50",
     xlab = "x", ylab = "CDF")
lines(x_vals, cdf_norm, col = "red", lwd = 2, lty = 2)
legend("bottomright", legend = c("Binomial CDF", "Normal CDF"),
       col = c("blue", "red"), lwd = 2, lty = c(1, 2))

# Outputs mean and standard deviation
print(paste("Mean =", mean_binom, "and SD =", sd_binom))









# PART C **********************************************************
# *****************************************************************

# Defines variables
p <- 0.1
n <- 50
mean_binom <- n * p
sd_binom <- sqrt(n * p * (1 - p))

# Computes CDF for Binomial distribution
x_vals <- 0:n
cdf_binom <- pbinom(x_vals, size = n, prob = p)

# Compute CDF for approximating Normal distribution
cdf_norm <- pnorm(x_vals, mean = mean_binom, sd = sd_binom)

# Plots CDFs
plot(x_vals, cdf_binom, type = "s", col = "blue", lwd = 2,
     main = "CDF: Binomial (blue) vs Normal Approximation (red) for p=0.1",
     xlab = "x", ylab = "CDF")
lines(x_vals, cdf_norm, col = "red", lwd = 2, lty = 2)
legend("bottomright", legend = c("Binomial CDF", "Normal CDF"),
       col = c("blue", "red"), lwd = 2, lty = c(1, 2))

# Outputs mean and standard deviation
print(paste("Mean =", mean_binom, "and SD =", sd_binom))
