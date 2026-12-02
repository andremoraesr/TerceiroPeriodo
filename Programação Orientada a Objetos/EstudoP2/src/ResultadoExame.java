public class ResultadoExame<T>{
    private String nome;
    private T resultado;

    public ResultadoExame(String n, T result) {
        this.nome = n;
        this.resultado = result;
    }

    public T getResultado() {
        return this.resultado;
    }

    public String exibirResultado() {
        return "Exame: " + this.nome + " - Resultado: " + this.resultado;
    }
}
