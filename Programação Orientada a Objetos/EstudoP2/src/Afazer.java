public class Afazer {
    private String descricao;
    private boolean concluido;

    public Afazer(String d, boolean c) {
        this.descricao = d;
        this.concluido = c;
    }

    public String getDescricao(){
        return this.descricao;
    }

    public boolean isConcluido(){
        return this.concluido;
    }

    public void marcarConcluido(){
        this.concluido = true;
    }

    public String formataConcluido() {
        return concluido ? "[X]" : "[ ]";
    }

    public abstract void imprimir();
}
