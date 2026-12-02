import javax.swing.*;
import java.awt.*;
import java.awt.event.ActionEvent;
import java.awt.event.ActionListener;

public class NaoSei {
    JFrame janela = new JFrame();
    JButton b1 = new JButton(">>");
    JButton b2 = new JButton("<<");
    JTextField campo1 = new JTextField("1", 2);
    JTextField campo2 = new JTextField("2", 2);
    JPanel painel = new JPanel();

    public NaoSei() {
        janela.setSize(400, 300);
        janela.setDefaultCloseOperation(WindowConstants.EXIT_ON_CLOSE);
        painel.setLayout(new FlowLayout());
        painel.add(b1);
        painel.add(campo1);
        painel.add(campo2);
        painel.add(b2);
        janela.getContentPane().add(painel);

        b1.addActionListener(new ActionListener() {
            @Override
            public void actionPerformed(ActionEvent e) {
                String s = campo1.getText();
                campo2.setText(s);
            }
        });

        b2.addActionListener(new ActionListener() {
            @Override
            public void actionPerformed(ActionEvent e) {
                String r = campo2.getText();
                campo1.setText(r);
            }
        });

        janela.setVisible(true);
    }
}
