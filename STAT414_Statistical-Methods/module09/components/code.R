# Loads envStats package
library(EnvStats)

###########################################################
# QUESTION 1: NORMAL DISTRIBUTION ANALYSIS (μ = 10, σ = 2)
###########################################################

# 1(a): Calculates quantiles at p = 0.025, 0.05, 0.95, 0.975
mu <- 10
sigma <- 2
probs <- c(0.025, 0.05, 0.95, 0.975)
quantiles_norm <- qnorm(probs, mean = mu, sd = sigma)
print("Normal Distribution Quantiles:")
print(data.frame(Probability = probs, Quantile = quantiles_norm))

# 1(b): Computes symmetric tolerance intervals using exact population parameters
# For 90% coverage:
TI90_exact <- c(qnorm(0.05, mean = mu, sd = sigma),
                qnorm(0.95, mean = mu, sd = sigma))
# For 95% coverage:
TI95_exact <- c(qnorm(0.025, mean = mu, sd = sigma),
                qnorm(0.975, mean = mu, sd = sigma))
print("Exact (symmetric) Tolerance Intervals (Normal):")
print(data.frame(Coverage = c("90%", "95%"),
                 Lower = c(TI90_exact[1], TI95_exact[1]),
                 Upper = c(TI90_exact[2], TI95_exact[2])))

# 1(c): Generates alternative intervals with equivalent coverage
# For 90% coverage:
delta_90 <- seq(-0.04, 0.04, length.out = 9)
p0_90 <- 0.05
coverage_90 <- 0.90
TI90_intervals <- sapply(delta_90, function(delta) {
  lower <- qnorm(p0_90 + delta, mean = mu, sd = sigma)
  upper <- qnorm(p0_90 + coverage_90 + delta, mean = mu, sd = sigma)
  c(lower, upper)
})
TI90_intervals <- t(TI90_intervals)  # rows: [lower, upper]
length_TI90 <- TI90_intervals[,2] - TI90_intervals[,1]

# For 95% coverage:
delta_95 <- seq(-0.018, 0.018, length.out = 9)
p0_95 <- 0.025
coverage_95 <- 0.95
TI95_intervals <- sapply(delta_95, function(delta) {
  lower <- qnorm(p0_95 + delta, mean = mu, sd = sigma)
  upper <- qnorm(p0_95 + coverage_95 + delta, mean = mu, sd = sigma)
  c(lower, upper)
})
TI95_intervals <- t(TI95_intervals)
length_TI95 <- TI95_intervals[,2] - TI95_intervals[,1]

print("Alternative Tolerance Intervals (Normal, 90% Coverage):")
print(data.frame(delta = delta_90, Lower = TI90_intervals[,1],
                 Upper = TI90_intervals[,2], Length = length_TI90))
print("Alternative Tolerance Intervals (Normal, 95% Coverage):")
print(data.frame(delta = delta_95, Lower = TI95_intervals[,1],
                 Upper = TI95_intervals[,2], Length = length_TI95))

# 1(d): Visualizes interval length vs. δ
# For 90% coverage:
plot(delta_90, length_TI90, type = "b", pch = 19, col = "blue",
     xlab = "delta", ylab = "Interval Length",
     main = "Normal Dist. (90% Coverage): Length vs. delta")
abline(v = 0, col = "red", lty = 2)

# For 95% coverage:
plot(delta_95, length_TI95, type = "b", pch = 19, col = "blue",
     xlab = "delta", ylab = "Interval Length",
     main = "Normal Dist. (95% Coverage): Length vs. delta")
abline(v = 0, col = "red", lty = 2)

# Note: Symmetric case (δ = 0) produces shortest interval length

# 1(e): Computes 90% tolerance interval from n=25 sample
set.seed(123)
sample_norm <- rnorm(25, mean = mu, sd = sigma)
print("Random Sample from Normal Distribution:")
print(sample_norm)

# Computing 90% tolerance interval with 95% confidence level
TI90_sample <- tolIntNorm(sample_norm, coverage = 0.90, conf.level = 0.95)
print("90% Tolerance Interval from Sample (Normal):")
print(TI90_sample)
print("Exact 90% Tolerance Interval (Normal):")
print(TI90_exact)

###########################################################
# QUESTION 2: LOGNORMAL DISTRIBUTION ANALYSIS (θ = 4, τ = 1)
###########################################################

# Parameters: meanlog = θ, sdlog = τ
theta <- 4   # meanlog
tau <- 1     # sdlog

# 2(a): Calculates quantiles at p = 0.025, 0.05, 0.95, 0.975
quantiles_lnorm <- qlnorm(probs, meanlog = theta, sdlog = tau)
print("Lognormal Distribution Quantiles:")
print(data.frame(Probability = probs, Quantile = quantiles_lnorm))

# 2(b): Computes exact symmetric tolerance intervals
# For 90% coverage:
TI90_exact_lnorm <- c(qlnorm(0.05, meanlog = theta, sdlog = tau),
                      qlnorm(0.95, meanlog = theta, sdlog = tau))
# For 95% coverage:
TI95_exact_lnorm <- c(qlnorm(0.025, meanlog = theta, sdlog = tau),
                      qlnorm(0.975, meanlog = theta, sdlog = tau))
print("Exact Tolerance Intervals (Lognormal):")
print(data.frame(Coverage = c("90%", "95%"),
                 Lower = c(TI90_exact_lnorm[1], TI95_exact_lnorm[1]),
                 Upper = c(TI90_exact_lnorm[2], TI95_exact_lnorm[2])))

# 2(c): Generates alternative intervals with equivalent coverage
# For 90% coverage:
delta_90_ln <- seq(-0.04, 0.04, length.out = 9)
p0_90_ln <- 0.05
coverage_90_ln <- 0.90
TI90_intervals_ln <- sapply(delta_90_ln, function(delta) {
  lower <- qlnorm(p0_90_ln + delta, meanlog = theta, sdlog = tau)
  upper <- qlnorm(p0_90_ln + coverage_90_ln + delta, meanlog = theta, sdlog = tau)
  c(lower, upper)
})
TI90_intervals_ln <- t(TI90_intervals_ln)
length_TI90_ln <- TI90_intervals_ln[,2] - TI90_intervals_ln[,1]

# For 95% coverage:
delta_95_ln <- seq(-0.018, 0.018, length.out = 9)
p0_95_ln <- 0.025
coverage_95_ln <- 0.95
TI95_intervals_ln <- sapply(delta_95_ln, function(delta) {
  lower <- qlnorm(p0_95_ln + delta, meanlog = theta, sdlog = tau)
  upper <- qlnorm(p0_95_ln + coverage_95_ln + delta, meanlog = theta, sdlog = tau)
  c(lower, upper)
})
TI95_intervals_ln <- t(TI95_intervals_ln)
length_TI95_ln <- TI95_intervals_ln[,2] - TI95_intervals_ln[,1]

print("Alternative Tolerance Intervals (Lognormal, 90% Coverage):")
print(data.frame(delta = delta_90_ln, Lower = TI90_intervals_ln[,1],
                 Upper = TI90_intervals_ln[,2], Length = length_TI90_ln))
print("Alternative Tolerance Intervals (Lognormal, 95% Coverage):")
print(data.frame(delta = delta_95_ln, Lower = TI95_intervals_ln[,1],
                 Upper = TI95_intervals_ln[,2], Length = length_TI95_ln))

# 2(d): Visualizes interval length vs. δ
# For 90% coverage:
plot(delta_90_ln, length_TI90_ln, type = "b", pch = 19, col = "blue",
     xlab = "delta", ylab = "Interval Length",
     main = "Lognormal Dist. (90% Coverage): Length vs. delta")
abline(v = 0, col = "red", lty = 2)

# For 95% coverage:
plot(delta_95_ln, length_TI95_ln, type = "b", pch = 19, col = "blue",
     xlab = "delta", ylab = "Interval Length",
     main = "Lognormal Dist. (95% Coverage): Length vs. delta")
abline(v = 0, col = "red", lty = 2)

# Note: Symmetric case (δ = 0) yields shortest interval length

# 2(e): Computes 90% tolerance interval from n=25 sample
set.seed(123)
sample_lnorm <- rlnorm(25, meanlog = theta, sdlog = tau)
print("Random Sample from Lognormal Distribution:")
print(sample_lnorm)

# Computing 90% tolerance interval with 95% confidence level
TI90_sample_ln <- tolIntLnorm(sample_lnorm, coverage = 0.90, conf.level = 0.95)
print("90% Tolerance Interval from Sample (Lognormal):")
print(TI90_sample_ln)
print("Exact 90% Tolerance Interval (Lognormal):")
print(TI90_exact_lnorm)
