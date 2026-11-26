:- dynamic product/2.

add_product(Name, Price) :-
    number(Price), Price >= 0,
    assertz(product(Name, Price)),
    format('Produto "~w" cadastrado com sucesso.~n', [Name]).

list_products :-
    (   \+ product(_, _)
    ->  writeln('Nenhum produto cadastrado.')
    ;   writeln('--- Produtos Cadastrados ---'),
        forall(
            product(Name, Price),
            format('- ~w: R$ ~2f~n', [Name, Price])
        )
    ).

most_expensive(Name, Price) :-
    once((
        product(Name, Price),
        \+ (product(_, OtherPrice), OtherPrice > Price)
    )).

cheapest(Name, Price) :-
    once((
        product(Name, Price),
        \+ (product(_, OtherPrice), OtherPrice < Price)
    )).

show_most_expensive :-
    (   most_expensive(Name, Price)
    ->  format('Mais caro: ~w (R$ ~2f)~n', [Name, Price])
    ;   writeln('Nenhum produto cadastrado.')
    ).

show_cheapest :-
    (   cheapest(Name, Price)
    ->  format('Mais barato: ~w (R$ ~2f)~n', [Name, Price])
    ;   writeln('Nenhum produto cadastrado.')
    ).
