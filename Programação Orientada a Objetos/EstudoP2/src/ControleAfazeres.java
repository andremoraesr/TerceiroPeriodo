import java.util.ArrayList;

public class ControleAfazeres {
    private ArrayList<Afazer> afazeres = new ArrayList<>();

    public void adicionar(Afazer a) {
        afazeres.add(a);
    }

    public void listar() {
        for(Afazer a : afazeres) {
            a.imprimir();
        }
    }
}
