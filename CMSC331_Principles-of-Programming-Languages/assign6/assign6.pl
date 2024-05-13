% Here is some data to test questions 1 and 2
parent(stephanie, youssef).
parent(mahmoud, youssef).
parent(leona, nathan).
parent(don, nathan).
parent(leona, cheryl).
parent(don, cheryl).

female(stephanie).
female(cheryl).
female(leona).

male(mahmoud).
male(youssef).
male(nathan).
male(don).

% Question 1 (5 points) - Using the family relations defined above, write a structure that defines mother(X, Y) as "X is Y's mother".
% Uncomment and complete the below stub. See Prolog slides on Blackboard for a hint.
mother(X, Y) :-
    female(X),
    parent(X,Y).
	
% Question 2 (5 points) - Using the family relations defined above, write a structure that defines sister(X,Y) as "X is Y's sister".
% Uncomment and complete the below stub. Use dif(X,Y) to check that X and Y are not the same person
sister(X, Y) :-
    dif(X, Y),
    female(X),
    parent(Z,X),
    parent(Z,Y).

% Question 3 (10 points) - Define max(X, L) as "X is the largest element in list L".
% Uncomment and complete the below stub. Use member(X, L) to check if X is in the list L. Use \+ for negation
max(X, L) :-
    member(X, L),
	\+ (member(Y,L), Y>X).
	
% Question 4 - (10 points) Define emptyInt to return true if the intersection of two lists is empty.
% Below are two base cases for question 4, followed by the stub of a rule. Uncomment and complete the stub.
emptyInt([],[]). % This base case says that the intersection is empty if both lists are empty
emptyInt([],_). % This base cases says that the intersection is empty if the first list is empty
emptyInt([H | T], L) :- 
    \+ member(H, L),
    emptyInt(T, L).
    

% Question 5 - (10 points) Define listUnion(UL, L1, L2) as "UL is the union of L1 and L2".
listUnion(UL, L1, L2) :-
    union(L1, L2, UL).

% Question 6 - (10 points) Define finalElement(X, L) as "X is the final element of the list L".
finalElement(X,L) :-
    last(L, X).
