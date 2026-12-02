public class NaoMarcado extends Afazer{

    public NaoMarcado(String d, boolean c) {
        super(d, c);
    }

    @Override
    public void imprimir() {
        System.out.println(this.formataConcluido() + " -> Descrição: " + getDescricao());
    }
}
