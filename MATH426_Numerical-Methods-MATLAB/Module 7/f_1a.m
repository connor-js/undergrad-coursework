% Q1 PART A: Piecewise function of one variable
% Computes f(x) using logical subscripting on interval [0, 4]
% f(x) = 2x if x <= 1/2
%      = -2(x-1) if 1/2 < x <= 1
%      = ln(x) if x > 1

function y = f_1a(x)
    % Initializes output array with same dimensions as input
    y = zeros(size(x));
    
    % Applies first condition: x <= 0.5
    conditionOne = (x <= 0.5);
    y(conditionOne) = 2 * x(conditionOne);
    
    % Applies second condition: 0.5 < x <= 1
    conditionTwo = (x > 0.5) & (x <= 1);
    y(conditionTwo) = -2 * (x(conditionTwo) - 1);
    
    % Applies third condition: x > 1
    conditionThree = (x > 1);
    y(conditionThree) = log(x(conditionThree));
end
