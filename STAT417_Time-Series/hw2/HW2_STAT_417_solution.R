## ----setup, include=FALSE-----------------------------------------------------
knitr::opts_chunk$set(echo = TRUE)


## -----------------------------------------------------------------------------
# Loads data and defines date, temperature columns
temperature_data <- read.csv("MinneapolisDailyMax_NEW.csv", check.names = FALSE)

temperature_data$date <- as.Date(temperature_data[["Date"]], format = "%m/%d/%Y")
temperature_data$maximum_temperature <- temperature_data[["Maximum Temperature degrees (F)"]]

# Creates monthly average maximum temperature data
temperature_data$month_start <- as.Date(format(temperature_data$date, "%Y-%m-01"))

monthly_temperature_data <- aggregate(
  maximum_temperature ~ month_start,
  data = temperature_data,
  FUN = mean
)

names(monthly_temperature_data) <- c(
  "month_start",
  "average_maximum_temperature"
)

# Creates monthly time series
series_start_year <- as.integer(format(monthly_temperature_data$month_start[1], "%Y"))
series_start_month <- as.integer(format(monthly_temperature_data$month_start[1], "%m"))

monthly_temperature_series <- ts(
  monthly_temperature_data$average_maximum_temperature,
  start = c(series_start_year, series_start_month),
  frequency = 12
)

summary(monthly_temperature_series)


## -----------------------------------------------------------------------------
# Plots monthly temperature series
plot(
  monthly_temperature_series,
  main = "Monthly Average Daily Maximum Temperature",
  ylab = "Temperature (F)",
  xlab = "Year"
)


## -----------------------------------------------------------------------------
# Decomposes series into seasonal, trend, random parts
temperature_decomposition <- stl(
  monthly_temperature_series,
  s.window = "periodic"
)

plot(temperature_decomposition)


## -----------------------------------------------------------------------------
# Defines time values and trend models
monthly_time_values <- as.numeric(time(monthly_temperature_series))
monthly_temperature_values <- as.numeric(monthly_temperature_series)
quadratic_time_values <- monthly_time_values^2

linear_trend_model <- lm(
  monthly_temperature_values ~ monthly_time_values
)

quadratic_trend_model <- lm(
  monthly_temperature_values ~ monthly_time_values + quadratic_time_values
)

summary(linear_trend_model)
summary(quadratic_trend_model)
anova(linear_trend_model, quadratic_trend_model)


## -----------------------------------------------------------------------------
# Compares linear and quadratic trend fits
plot(
  monthly_temperature_series,
  main = "Linear and Quadratic Trend Fits",
  ylab = "Temperature (F)",
  xlab = "Year"
)

lines(
  monthly_time_values,
  fitted(linear_trend_model),
  col = "red",
  lwd = 2
)

lines(
  monthly_time_values,
  fitted(quadratic_trend_model),
  col = "blue",
  lwd = 2
)

legend(
  "topright",
  legend = c("Linear", "Quadratic"),
  col = c("red", "blue"),
  lwd = 2
)


## -----------------------------------------------------------------------------
# Defines month values
month_values <- factor(
  cycle(monthly_temperature_series),
  levels = 1:12,
  labels = month.name
)

# Removes linear trend and models seasonality in the detrended series
detrended_temperature_series <- monthly_temperature_values - fitted(linear_trend_model)

detrended_seasonal_model <- lm(
  detrended_temperature_series ~ month_values
)

summary(detrended_seasonal_model)


## -----------------------------------------------------------------------------
# Plots the detrended series with monthly seasonal fitted values
plot(
  monthly_time_values,
  detrended_temperature_series,
  type = "l",
  main = "Detrended Series with Seasonal Fit",
  ylab = "Detrended Temperature (F)",
  xlab = "Year"
)

lines(
  monthly_time_values,
  fitted(detrended_seasonal_model),
  col = "blue",
  lwd = 2
)


## -----------------------------------------------------------------------------
# Fits the full trend and seasonality model
seasonal_temperature_model <- lm(
  monthly_temperature_values ~ monthly_time_values + month_values
)

summary(seasonal_temperature_model)


## -----------------------------------------------------------------------------
# Plots observed data with seasonal model fit
plot(
  monthly_temperature_series,
  main = "Trend and Seasonality Model",
  ylab = "Temperature (F)",
  xlab = "Year"
)

lines(
  monthly_time_values,
  fitted(seasonal_temperature_model),
  col = "blue",
  lwd = 2
)


## -----------------------------------------------------------------------------
# Checks residual pattern and autocorrelation
model_residuals <- residuals(seasonal_temperature_model)

plot(
  monthly_time_values,
  model_residuals,
  type = "l",
  main = "Residuals from Trend and Seasonality Model",
  ylab = "Residual",
  xlab = "Year"
)

abline(h = 0, col = "red", lwd = 2)

acf(
  model_residuals,
  main = "Residual Autocorrelation"
)

Box.test(
  model_residuals,
  lag = 12,
  type = "Ljung-Box"
)

