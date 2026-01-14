function [answer, count] = newton(equation, initial_guess, tolerance, max_tries)
    % Initial variables are defined
    answer = initial_guess;
    adjustment_amount = tolerance + 1;
    count = 0;

    % While loop runs while answer is not precise enough (if adjustement_amount 
    % is greater then preciseness) and we haven't used maximum number of
    % attempts (max_tries is less than or equal to count)
    while abs(adjustment_amount) > tolerance && count <= max_tries
        % Increments counts
        count = count + 1;

        % Calculates the derivative
        derivative = deriv(equation, answer, 0.0001);

        % Performs Newton iteration and updates the answer
        adjustment_amount = -equation(answer) / derivative;
        answer = answer + adjustment_amount;
    end
end

% Deriving sub-function
function F = deriv(f, x, h)
   F = (f(x+h) - f(x-h))/(2*h);
end

