import javax.swing.JOptionPane;
import java.util.Random;

public class AtspekSkaiciu {
    public static void main(String[] args) {
        Random rand = new Random();
        boolean zaistiDarKarta;
        
        do {
            int slaptasSkaicius = rand.nextInt(100) + 1; // Sugalvotas skaičius nuo 1 iki 100
            boolean atspeta = false;
            
            JOptionPane.showMessageDialog(null, "Sveikas atvykęs į žaidimą 'Atspėk skaičių'!\nAš sugalvojau skaičių nuo 1 iki 100. Bandyk jį atspėti!");
            
            while (!atspeta) {
                String ivestis = JOptionPane.showInputDialog("Įveskite savo spėjimą:");
                if (ivestis == null) {
                    JOptionPane.showMessageDialog(null, "Žaidimas nutrauktas.");
                    return;
                }
                
                try {
                    int spejimas = Integer.parseInt(ivestis);
                    if (spejimas < 1 || spejimas > 100) {
                        JOptionPane.showMessageDialog(null, "Mano pasirinktas skaičius nuo 1 iki 100!");
                        continue;
                    }
                    
                    if (spejimas < slaptasSkaicius) {
                        JOptionPane.showMessageDialog(null, "Mano skaičius yra didesnis!");
                    } else if (spejimas > slaptasSkaicius) {
                        JOptionPane.showMessageDialog(null, "Mano skaičius yra mažesnis!");
                    } else {
                        JOptionPane.showMessageDialog(null, "Sveikinimai! Teisingai atspėjote mano skaičių, jis buvo " + slaptasSkaicius);
                        atspeta = true;
                    }
                } catch (NumberFormatException e) {
                    JOptionPane.showMessageDialog(null, "Prašome įvesti sveikąjį skaičių!");
                }
            }
            
            int pasirinkimas = JOptionPane.showConfirmDialog(null, "Ar norite žaisti dar kartą?", "Žaidimo pabaiga", JOptionPane.YES_NO_OPTION);
            zaistiDarKarta = (pasirinkimas == JOptionPane.YES_OPTION);
        } while (zaistiDarKarta);
        
        JOptionPane.showMessageDialog(null, "Ačiū, kad žaidėte! Iki kito karto :)");
    }
}
