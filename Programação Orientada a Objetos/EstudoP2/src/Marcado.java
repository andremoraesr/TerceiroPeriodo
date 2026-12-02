public class Marcado extends Afazer{
    private String inicio, fim;

    public Marcado(String d, boolean c, String i, String f) {
        super(d,c);
        this.inicio = i;
        this.fim = f;
    }

    @Override
    public void imprimir() {
        System.out.println(this.formataConcluido() + " -> Descrição: " + getDescricao() + " || " + this.inicio + " às " + this.fim);
    }
}
