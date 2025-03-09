# 1(a) ******************************************************************
# ***********************************************************************

# Loads EnvStats, subset data and log-transform TcCB
library(EnvStats)
data(EPA.94b.tccb.df)
attach(EPA.94b.tccb.df)
refData <- subset(EPA.94b.tccb.df, Area == "Reference")
log_TcCB <- log(refData$TcCB)

# Plots histogram with normal curve overlay and generates Q-Q plot for normality check
hist(log_TcCB, probability = TRUE, main = "Histogram of log(TcCB) with Normal Curve", xlab = "log(TcCB)", col = "lightblue", border = "black")
x_vals <- seq(min(log_TcCB), max(log_TcCB), length = 100)
lines(x_vals, dnorm(x_vals, mean = mean(log_TcCB), sd = sd(log_TcCB)), col = "red", lwd = 2)
qqnorm(log_TcCB, main = "Q-Q Plot of log(TcCB)")
qqline(log_TcCB, col = "red")






# 1(b) ******************************************************************
# ***********************************************************************

# Computes sample size and estimates μ and σ² using Method of Moments and Maximum Likelihood Estimator
n <- length(log_TcCB)
mu_MME <- mean(log_TcCB)
sigma2_MME <- sum((log_TcCB - mu_MME)^2) / n
mu_MLE <- mu_MME
sigma2_MLE <- sigma2_MME

# Computes Minimum Variance Unbiased Estimator (MVUE) for μ and σ² using sample variance with n-1 as denominator
mu_MVUE <- mu_MME
sigma2_MVUE <- var(log_TcCB)

# Print the estimates for μ and σ²
cat("Estimates for log-transformed TcCB (Reference area):\n")
cat("------------------------------------------------------\n")
cat("MME for μ       :", mu_MME, "\n")
cat("MLE for μ       :", mu_MLE, "\n")
cat("MVUE for μ      :", mu_MVUE, "\n")
cat("MME/MLE for σ²  :", sigma2_MME, "\n")
cat("MVUE for σ²     :", sigma2_MVUE, "\n")


# 2(d) ******************************************************************
# ***********************************************************************

# Performs comparison between MME and MVUE, for σ^2, by calculating ratio
# and the difference, and then displaying them.
ratio_sigma2 <- sigma2_MME / sigma2_MVUE
difference_sigma2 <- sigma2_MME - sigma2_MVUE

cat("2(d) Comparison of Variance Estimates:\n")
cat("---------------------------------\n")
cat("Ratio (MME/MVUE)      :", ratio_sigma2, "\n")
cat("Difference (MME - MVUE) :", difference_sigma2, "\n")