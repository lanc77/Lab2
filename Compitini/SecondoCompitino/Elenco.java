import java.io.BufferedReader;
import java.io.FileReader;
import java.io.IOException;
import java.util.Arrays;
import java.util.Comparator;
import java.util.HashSet;
import java.util.Set;

public class Elenco{

    public static void main(String[] args) {
        if (args.length < 1) {
            System.err.println("Errore");
            System.exit(1);
        }
        Set<String> lineeSet = new HashSet<>();
        try{
            BufferedReader br = new BufferedReader(new FileReader(args[0]));
            String linea;
            while ((linea = br.readLine()) != null) {
                lineeSet.add(linea + "\n");
            }
            br.close();
        } catch (IOException e) {
            System.err.println("Errore: " + e);
            System.exit(1);
        }

        String[] lineeArray = lineeSet.toArray(new String[0]);

        Arrays.sort(lineeArray, new Comparator<String>() {
            @Override
            public int compare(String s1, String s2) {
                int lenDiff = s1.length() - s2.length();
                if (lenDiff != 0) {
                    return lenDiff;
                }
                return s1.compareTo(s2);
            }
        });

     
        for (String s : lineeArray) {
            System.out.print(s);
        }   
    }
}