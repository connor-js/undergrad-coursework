# Load the library
library(EnvStats)

# Loads the data
attach(EPA.94b.tccb.df)
TcCB.Ref <- TcCB[Area == "Reference"]
TcCB.Cleanup <- TcCB[Area == "Cleanup"]
detach(EPA.94b.tccb.df)

# *********************************************************************
# Question 1: Evaluates theoretical model (log normal) for each variable
# *********************************************************************


# (a) Plots histogram with log normal curve for reference area data
# ---------------------------------------------------------------------

# Plot histogram for reference data with density scaling
hist(TcCB.Ref,
     probability = TRUE,
     main = "Histogram of TcCB (Reference Area)",
     xlab = "TcCB Measurements",
     col = "lightgray",
     border = "black")

# Overlays log-normal density curve
curve(dlnorm(x,meanlog = mean(log(TcCB.Ref)),sdlog = sd(log(TcCB.Ref))),
      add = TRUE,
      col = "red",
      lwd = 2)




# (b) Performs goodness of fit test for log-normality using gofTest()
# ---------------------------------------------------------------------
gof_result_ref <- gofTest(TcCB.Ref, distribution = "lnorm")
print(gof_result_ref)




# Repeats (a) and (b) for the Cleanup area
# ---------------------------------------------------------------------
hist(TcCB.Cleanup, 
     probability = TRUE, 
     main = "Histogram of TcCB (Cleanup Area)",
     xlab = "TcCB Measurements",
     col = "lightgray",
     border = "black")

curve(dlnorm(x, meanlog = mean(log(TcCB.Cleanup)), sdlog = sd(log(TcCB.Cleanup))),
      add = TRUE,
      col = "blue",
      lwd = 2)

gof_result_cleanup <- gofTest(TcCB.Cleanup, distribution = "lnorm")
print(gof_result_cleanup)










# *********************************************************************
# Question 2: Bootstrapping to estimate mean of log transformed data
# *********************************************************************

# Log transforms data and loads bootstrapping library then sets seed1
# for reproducability
ln.TcCB.Ref <- log(TcCB.Ref)
ln.TcCB.Cleanup <- log(TcCB.Cleanup)
library(boot)
set.seed(123)

# Defines bootstrap function for computing mean
boot_mean <- function(data, indices) {
  # Generates bootstrap sample and returns mean
  sample_data <- data[indices]
  return(mean(sample_data))
}






# (a) Bootstraps to estimate the mean and standard error for each subset
# ---------------------------------------------------------------------
# For Reference area
boot_ref <- boot(data = ln.TcCB.Ref, statistic = boot_mean, R = 1000)
boot_mean_ref <- mean(ln.TcCB.Ref)  # Gets sample mean of log-transformed data
boot_se_ref <- sd(boot_ref$t)       # Bootstraps standard error

# For Cleanup area
boot_cleanup <- boot(data = ln.TcCB.Cleanup, statistic = boot_mean, R = 1000)
boot_mean_cleanup <- mean(ln.TcCB.Cleanup)
boot_se_cleanup <- sd(boot_cleanup$t)





# (b) Calculates traditional standard errors
# ---------------------------------------------------------------------
trad_se_ref <- sd(ln.TcCB.Ref) / sqrt(length(ln.TcCB.Ref))
trad_se_cleanup <- sd(ln.TcCB.Cleanup) / sqrt(length(ln.TcCB.Cleanup))

# Prints results for Reference area
cat("Reference Area:\n")
cat("Mean of log-transformed data:", boot_mean_ref, "\n")
cat("Bootstrap Standard Error:", boot_se_ref, "\n")
cat("Traditional Standard Error (s/sqrt(n)):", trad_se_ref, "\n\n")

# Prints results for Cleanup area
cat("Cleanup Area:\n")
cat("Mean of log-transformed data:", boot_mean_cleanup, "\n")
cat("Bootstrap Standard Error:", boot_se_cleanup, "\n")
cat("Traditional Standard Error (s/sqrt(n)):", trad_se_cleanup, "\n")
