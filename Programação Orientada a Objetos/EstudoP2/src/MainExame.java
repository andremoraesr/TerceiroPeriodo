public class MainExame {
    public static void main(String []args) {
        ResultadoExame<Double> exame1 = new ResultadoExame<>("Glicemia", 92.5);
        ResultadoExame<String> exame2 = new ResultadoExame<>("Tipo sanguíneo", "A+");

        System.out.println(exame1.exibirResultado());
        System.out.println(exame2.exibirResultado());
    }
}
