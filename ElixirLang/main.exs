defmodule ProductRegistry do
  def start do
    loop([])
  end

  defp loop(products) do
    print_menu()

    case read_input("Escolha uma opção: ") do
      "1" ->
        products
        |> insert_product()
        |> loop()

      "2" ->
        list_products(products)
        loop(products)

      "3" ->
        show_extreme(products, :most_expensive)
        loop(products)

      "4" ->
        show_extreme(products, :cheapest)
        loop(products)

      "0" ->
        IO.puts("Encerrando o sistema...")

      :eof ->
        IO.puts("\nEncerrando o sistema...")

      _ ->
        IO.puts("Opção inválida. Tente novamente.")
        loop(products)
    end
  end

  defp print_menu do
    IO.puts("\n=== Cadastro de Produtos ===")
    IO.puts("1. Inserir produto")
    IO.puts("2. Listar todos os produtos")
    IO.puts("3. Exibir produto mais caro")
    IO.puts("4. Exibir produto mais barato")
    IO.puts("0. Sair")
  end

  defp insert_product(products) do
    name = read_input("Nome do produto: ")
    price_str = read_input("Preço do produto: ")

    case parse_price(price_str) do
      {:ok, price} ->
        new_product = %{name: name, price: price}
        IO.puts("Produto '#{name}' cadastrado com sucesso!")
        products ++ [new_product]

      :error ->
        IO.puts("Preço inválido. O produto não foi cadastrado.")
        products
    end
  end

  defp list_products([]) do
    IO.puts("\nNenhum produto cadastrado.")
  end

  defp list_products(products) do
    IO.puts("\n--- Lista de Produtos ---")

    Enum.each(products, fn %{name: name, price: price} ->
      IO.puts("- #{name}: R$ #{format_price(price)}")
    end)
  end

  defp show_extreme([], _type) do
    IO.puts("\nNenhum produto cadastrado.")
  end

  defp show_extreme(products, :most_expensive) do
    %{name: name, price: price} = Enum.max_by(products, & &1.price)
    IO.puts("\nProduto mais caro: #{name} (R$ #{format_price(price)})")
  end

  defp show_extreme(products, :cheapest) do
    %{name: name, price: price} = Enum.min_by(products, & &1.price)
    IO.puts("\nProduto mais barato: #{name} (R$ #{format_price(price)})")
  end

  defp read_input(prompt) do
    case IO.gets(prompt) do
      :eof -> :eof
      input -> String.trim(input)
    end
  end

  defp parse_price(price_str) when is_binary(price_str) do
    price_str
    |> String.replace(",", ".")
    |> Float.parse()
    |> case do
      {price, ""} when price >= 0 -> {:ok, price}
      _ -> :error
    end
  end

  defp parse_price(_), do: :error

  defp format_price(price) do
    :erlang.float_to_binary(price, decimals: 2)
  end
end

ProductRegistry.start()
