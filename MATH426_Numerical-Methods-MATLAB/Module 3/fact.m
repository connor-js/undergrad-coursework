% Factorial calculating function
function F = fact(n)
    % Initiallizes as F as 1 for multiplication
    F = 1;

    % Basic for loop that multilplies from 1 to n
    for i = 1:n
        F = F * i;
    end
end