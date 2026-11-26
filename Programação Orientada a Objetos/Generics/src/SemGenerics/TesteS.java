package SemGenerics;

public class TesteS {
    public static void main (String[] args) {
        PilhaSemGenerics pilha = new PilhaSemGenerics();

        pilha.push("Andre");
        pilha.push(20);
        pilha.push(20.17);
        pilha.push("Napoleão");

        String s1 = (String) pilha.pop();
        System.out.println(s1);
        double s2 = (double) pilha.pop();
        System.out.println(s2);
        int s3 = (int) pilha.pop();
        System.out.println(s3);
        int s4 = (int) pilha.pop();     //vai dar erro, pois "Andre" não pode sofrer cast para int.
        System.out.println(s4);

    }
}
