% Q1 PART B: Piecewise function of two variables
% Computes f(x,y) using logical subscripting on [0,2] x [0,2]
% f(x,y) = xy if x < 1 and y < 1
%        = -y(x-2) if x >= 1 and y < 1
%        = (x-2)(y-2) if x >= 1 and y >= 1
%        = -x(y-2) if x < 1 and y >= 1

function Z = f_1b(X, Y)
    % Initializes output array with same dimensions as input
    Z = zeros(size(X));
    
    % Applies first condition: x < 1 and y < 1
    conditionOne = (X < 1) & (Y < 1);
    Z(conditionOne) = X(conditionOne) .* Y(conditionOne);
    
    % Applies second condition: x >= 1 and y < 1
    conditionTwo = (X >= 1) & (Y < 1);
    Z(conditionTwo) = -Y(conditionTwo) .* (X(conditionTwo) - 2);
    
    % Applies third condition: x >= 1 and y >= 1
    conditionThree = (X >= 1) & (Y >= 1);
    Z(conditionThree) = (X(conditionThree) - 2) .* (Y(conditionThree) - 2);
    
    % Applies fourth condition: x < 1 and y >= 1
    conditionFour = (X < 1) & (Y >= 1);
    Z(conditionFour) = -X(conditionFour) .* (Y(conditionFour) - 2);
end
