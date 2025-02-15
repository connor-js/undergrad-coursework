# Loadas packages and data
library(EnvStats)
library(readxl)
library(pastecs)

halibut <- read_excel("halibut_df.xls")

# Computetes the five number summary for both variables
fivenum(halibut$cpue, na.rm = TRUE)
fivenum(halibut$biomass, na.rm = TRUE)

# Graphs the two variables
# Graphs for CPUE
hist(halibut$cpue, main="Histogram of CPUE", xlab="CPUE", col="lightblue", border="black")
boxplot(halibut$cpue, main="Boxplot of CPUE", ylab="CPUE", col="lightgreen")
stripchart(halibut$cpue, vertical=TRUE, method="jitter", main="Stripchart of CPUE", xlab="CPUE", pch=16, col="blue")
plot(seq(0, 1, length.out=length(halibut$cpue)), quantile(halibut$cpue, probs=seq(0, 1, length.out=length(halibut$cpue)), names=FALSE), type="l", main="Quantile Plot of CPUE", xlab="Probability", ylab="CPUE Quantiles", col="brown")
qqnorm(halibut$cpue, main="Normal Q-Q Plot of CPUE", xlab="Theoretical Quantiles", ylab="Sample Quantiles", col="darkred"); qqline(halibut$cpue, col="blue", lwd=2)
(tmp <- qqnorm(halibut$cpue, plot.it=FALSE)); plot((tmp$x+tmp$y)/2, tmp$y-tmp$x, main="Tukey Mean-Difference Q-Q Plot of CPUE", xlab="Average of Q-Q Coordinates", ylab="Difference of Q-Q Coordinates", pch=16, col="orange", ylim=range(c(tmp$y - tmp$x, 0))); abline(h=0, col="red", lwd=2)

# Graphs for Biomass
hist(halibut$biomass, main="Histogram of Biomass", xlab="Biomass", col="lightblue", border="black")
boxplot(halibut$biomass, main="Boxplot of Biomass", ylab="Biomass", col="lightgreen")
stripchart(halibut$biomass, vertical=TRUE, method="jitter", main="Stripchart of Biomass", xlab="Biomass", pch=16, col="blue")
plot(seq(0, 1, length.out=length(halibut$biomass)), quantile(halibut$biomass, probs=seq(0, 1, length.out=length(halibut$biomass)), names=FALSE), type="l", main="Quantile Plot of Biomass", xlab="Probability", ylab="Biomass Quantiles", col="brown")
qqnorm(halibut$biomass, main="Normal Q-Q Plot of Biomass", xlab="Theoretical Quantiles", ylab="Sample Quantiles", col="darkred"); qqline(halibut$biomass, col="blue", lwd=2)
(tmp <- qqnorm(halibut$biomass, plot.it=FALSE)); plot((tmp$x+tmp$y)/2, tmp$y-tmp$x, main="Tukey Mean-Difference Q-Q Plot of Biomass", xlab="Average of Q-Q Coordinates", ylab="Difference of Q-Q Coordinates", pch=16, col="orange", ylim=range(c(tmp$y - tmp$x, 0))); abline(h=0, col="red", lwd=2)



# Box-Cox to find what transformation is the most appropriate to make normal
library(EnvStats)  # Ensure EnvStats is installed

# Define the lambda values
lambda <- seq(-2, 2, by=0.5)

#########################
# For CPUE
#########################

# Computes PPCC for each lambda for CPUE
ppcc_cpue <- sapply(lambda, function(lam) { 
  transformed <- if(lam == 0) log(halibut$cpue) else (halibut$cpue^lam - 1) / lam; 
  qq <- qqnorm(transformed, plot.it = FALSE); 
  cor(qq$x, qq$y) 
})
# Plots PPCC vs lambda for CPUE
plot(lambda, ppcc_cpue, type = "b", main = "CPUE PPCC vs Lambda", xlab = "Lambda", ylab = "PPCC")

# Sets up a 3x3 plot layout to display Q-Q plots for each lambda
par(mfrow = c(3, 3))
for(lam in lambda) { 
  transformed <- if(lam == 0) log(halibut$cpue) else (halibut$cpue^lam - 1) / lam; 
  qqnorm(transformed, main = paste("CPUE Q-Q Plot, lambda =", lam), xlab = "Theoretical Quantiles", ylab = "Sample Quantiles", col = "darkred"); 
  qqline(transformed, col = "blue", lwd = 2) 
}
par(mfrow = c(1, 1))  # Resets layout

#########################
# For Biomass
#########################

# Computes PPCC for each lambda for Biomass
ppcc_biomass <- sapply(lambda, function(lam) { 
  transformed <- if(lam == 0) log(halibut$biomass) else (halibut$biomass^lam - 1) / lam; 
  qq <- qqnorm(transformed, plot.it = FALSE); 
  cor(qq$x, qq$y) 
})
# Plots PPCC vs lambda for Biomass
plot(lambda, ppcc_biomass, type = "b", main = "Biomass PPCC vs Lambda", xlab = "Lambda", ylab = "PPCC")

# Sets up a 3x3 plot layout to display Q-Q plots for each lambda
par(mfrow = c(3, 3))
for(lam in lambda) { 
  transformed <- if(lam == 0) log(halibut$biomass) else (halibut$biomass^lam - 1) / lam; 
  qqnorm(transformed, main = paste("Biomass Q-Q Plot, lambda =", lam), xlab = "Theoretical Quantiles", ylab = "Sample Quantiles", col = "darkred"); 
  qqline(transformed, col = "blue", lwd = 2) 
}
par(mfrow = c(1, 1))  # Resets layout

stat.desc(halibut$cpue, basic = TRUE, desc = TRUE, norm = TRUE)
stat.desc(halibut$biomass, basic = TRUE, desc = TRUE, norm = TRUE)

