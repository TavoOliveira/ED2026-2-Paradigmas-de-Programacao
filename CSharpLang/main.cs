var catalog = new ProductCatalog();
var menu = new ConsoleMenu(catalog);
menu.Run();

public record class Product
{
    public string Name { get; }
    public decimal Price { get; }

    public Product(string name, decimal price)
    {
        if (string.IsNullOrWhiteSpace(name))
            throw new ArgumentException("O nome não pode ser vazio");

        if (price < 0)
            throw new ArgumentOutOfRangeException(nameof(price), "O preço não pode ser negativo");

        Name = name;
        Price = price;
    }

    public override string ToString() => $"{Name} - R$ {Price}";
}

public class ProductCatalog
{
    private readonly List<Product> products = new List<Product>();

    public void Add(Product product) => products.Add(product);

    public IReadOnlyList<Product> GetAll() => products.AsReadOnly();

    public Product? GetMostExpensive() => products.MaxBy(p => p.Price);

    public Product? GetCheapest() => products.MinBy(p => p.Price);
}

public class ConsoleMenu(ProductCatalog catalog)
{
    public void Run()
    {
        int option;
        do
        {
            ShowOptions();
            if (!int.TryParse(Console.ReadLine(), out option))
            {
                Console.WriteLine("Opção inválida.");
                option = -1;
                continue;
            }

            ExecuteOption(option);
        }
        while (option != 0);
    }

    private static void ShowOptions()
    {
        Console.WriteLine("\n=== Cadastro de Produtos ===");
        Console.WriteLine("1. Inserir produto");
        Console.WriteLine("2. Listar produtos");
        Console.WriteLine("3. Produto mais caro");
        Console.WriteLine("4. Produto mais barato");
        Console.WriteLine("0. Sair");
        Console.Write("Opção: ");
    }

    private void ExecuteOption(int option)
    {
        switch (option)
        {
            case 1: 
                InsertProduct(); 
                break;
            case 2: 
                ListProducts(); 
                break;
            case 3: 
                Show("Mais caro", catalog.GetMostExpensive()); 
                break;
            case 4: 
                Show("Mais barato", catalog.GetCheapest());
                break;
            case 0: 
                Console.WriteLine("Saindo..."); 
                break;
            default: 
                Console.WriteLine("Opção inválida."); 
                break;
        }
    }

    private void InsertProduct()
    {
        Console.Write("Nome: ");
        string name = Console.ReadLine() ?? "";

        Console.Write("Preço: ");
        if (!decimal.TryParse(Console.ReadLine(), out decimal price))
        {
            Console.WriteLine("Preço inválido.");
            return;
        }

        try
        {
            catalog.Add(new Product(name, price));
            Console.WriteLine("Produto cadastrado.");
        }
        catch (ArgumentException ex)
        {
            Console.WriteLine($"Erro: {ex.Message}");
        }
    }

    private void ListProducts()
    {
        var products = catalog.GetAll();
        if (products.Count == 0)
        {
            Console.WriteLine("Nenhum produto cadastrado.");
            return;
        }

        foreach (var product in products)
            Console.WriteLine(product);
    }

    private static void Show(string label, Product? product)
    {
        Console.WriteLine(product is not null
            ? $"{label}: {product}"
            : "Nenhum produto cadastrado.");
    }
}