package ComGenerics;

public class TesteC {
    public static void main(String[] args) {
        PilhaComGenerics<String> pilha = new PilhaComGenerics<>();

        pilha.push("Andre ");
        pilha.push("Napoleão ");
        pilha.push("Júlio César ");

        String s1 = pilha.pop();
        String s2 = pilha.pop();
        String s3 = pilha.pop();

        System.out.println("Nomes: " + s1 + s2 + s3);

        //pilha.push(17);     //vai dar erro, é intencional, perceber que não aceita outro tipo
    }
}
