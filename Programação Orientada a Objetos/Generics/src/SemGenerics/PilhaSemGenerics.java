package SemGenerics;

import java.util.Stack;

public class PilhaSemGenerics {
    private Stack<Object> stack = new Stack<>();

    public void push(Object x) {
        stack.add(x);
    }

    public Object pop() {
        return stack.pop();
    }

    public boolean isEmpty() {
        return stack.isEmpty();
    }
}
