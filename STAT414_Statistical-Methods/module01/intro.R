# Sample Program
x <- rnorm(100)
hist(x, nclass = 10, freq = FALSE)

# Importing Data
# Loads the Library and path
library(readxl)
setwd("/Users/connorspc/Desktop/R1")  # Set working directory

# Imports the entire data sheet and then creates new variable
mydata <- read_excel("Profit.xlsx")


# Exporting Data 
write.table(mydata, "output.txt")

# Histogram with Normal Curve
attach(mydata)
hist(PROFIT, 
     probability = TRUE, 
     breaks = seq(150, 1950, 300), 
     col = "lightblue")
curve(dnorm(x, mean = mean(PROFIT), sd = sd(PROFIT)), 
      col = "red", 
      add = TRUE)

# Scatter Plot
plot(POPULATION, PROFIT, main = "Scatter Plot of Profit vs. Population")

# Statistical Summary
SUM <- summary(mydata)
print(SUM)

# Hypothesis Test
t.test(PROFIT, mu = 900, alternative = "greater")

# Correlation
COR <- cor(PROFIT, POPULATION)
print(COR)

# Linear Regression
LM <- lm(PROFIT ~ POPULATION, data = mydata)
summary(LM)

# Box Plot
boxplot(PROFIT ~ BONUS, 
        xlab = "BONUS", 
        ylab = "PROFIT", 
        main = "Box Plot of Profit by BONUS", 
        col = "lightblue")

# Two-Sample T-Test
t.test(PROFIT ~ BONUS, alternative = "less")

detach(mydata)

# Saving Workspace
save.image("my_project.RData")

# Installing Rcmdr Package (Page 22-23)
install.packages("Rcmdr")
library(Rcmdr)