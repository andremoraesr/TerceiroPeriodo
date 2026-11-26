package ComGenerics;

import java.util.Stack;

public class PilhaComGenerics<T> {
    private Stack<T> stack = new Stack<>();

    public void push(T x) {
        stack.push(x);
    }

    public T pop() {
        return stack.pop();
    }

    public boolean isEmpty() {
        return stack.isEmpty();
    }
}
