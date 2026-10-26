import java.io.*;
import java.text.DateFormat;
import java.text.NumberFormat;
import java.text.SimpleDateFormat;
import java.util.*;
import java.util.regex.Matcher;
import java.util.regex.Pattern;
import java.util.regex.PatternSyntaxException;

 class StringProcessor {
    private final String source;
    private final String delimiters;
    private final List<String> tokens = new ArrayList<>();
    private final List<Integer> hexList = new ArrayList<>();
    private final List<Date> timeList = new ArrayList<>();
    private String firstTime = null;
    private String removed = "нет";
    private String modified;

    public StringProcessor(String source, String delimiters) {
        this.source = source;
        this.delimiters = delimiters;
    }

    private void tokenize() {
        if (delimiters.length() == 1 && !source.contains(delimiters + delimiters)) {
            for (String t : source.split(Pattern.quote(delimiters))) {
                if (!t.isEmpty()) tokens.add(t);
            }
        } else {
            StringTokenizer st = new StringTokenizer(source, delimiters);
            while (st.hasMoreTokens()) tokens.add(st.nextToken());
        }
    }

    public void process() {
        tokenize();
        Pattern hexPattern, timePattern;
        try {
            hexPattern = Pattern.compile("[+-]?[0-9A-Fa-f]+");
            timePattern = Pattern.compile("\\d{2}-\\d{2}-\\d{2}");
        } catch (PatternSyntaxException e) {
            System.out.println("Ошибка регулярного выражения: " + e.getMessage());
            return;
        }
        SimpleDateFormat parser = new SimpleDateFormat("mm-HH-ss");
        parser.setLenient(false);

        for (String t : tokens) {
            if (hexPattern.matcher(t).matches()) {
                try {
                    hexList.add(Integer.parseInt(t, 16));
                } catch (NumberFormatException e) {
                }
            } else {
                Matcher m = timePattern.matcher(t);
                if (m.matches()) {
                    try {
                        timeList.add(parser.parse(t));
                        if (firstTime == null) firstTime = t;
                    } catch (java.text.ParseException e) {
                        // некорректное время
                    }
                }
            }
        }

        StringBuilder sb = new StringBuilder(source);
        int random = new Random().nextInt(100);
        int pos = (firstTime != null)
                ? source.indexOf(firstTime) + firstTime.length()
                : source.length() / 2;
        sb.insert(pos, random);

        String cur = sb.toString();
        char[] chars = new char[cur.length()];
        cur.getChars(0, cur.length(), chars, 0);
        Set<String> tokenSet = new HashSet<>(tokens);
        search:
        for (int len = 1; len <= chars.length; len++) {
            for (int i = 0; i + len <= chars.length; i++) {
                if (chars[i] == '-') {
                    String sub = cur.substring(i, i + len);
                    if (!tokenSet.contains(sub)) {
                        sb.delete(i, i + len);
                        removed = sub;
                        break search;
                    }
                }
            }
        }
        modified = sb.toString();
    }

    public String buildResult() {
        Integer[] hex = hexList.toArray(new Integer[0]);
        Arrays.sort(hex, Comparator.naturalOrder());
        Date[] times = timeList.toArray(new Date[0]);
        Arrays.sort(times, Comparator.comparing(Date::getTime));

        DateFormat out = new SimpleDateFormat("HH:mm:ss");
        StringBuilder timesStr = new StringBuilder();
        for (Date d : times) timesStr.append(out.format(d)).append(' ');

        long sum = 0;
        for (Integer n : hex) sum += n;
        double share = tokens.isEmpty() ? 0 : (double) hex.length / tokens.size();
        NumberFormat percent = NumberFormat.getPercentInstance(Locale.GERMANY);
        NumberFormat money = NumberFormat.getCurrencyInstance(Locale.GERMANY);

        String reversed = new StringBuilder(modified).reverse().toString();

        return String.format(
                "Лексемы: %s%n" +
                "16-е числа (отсортированы): %s%n" +
                "Время (ММ-ЧЧ-СС) в формате чч:мм:сс: %s%n" +
                "Удалённая подстрока: \"%s\"%n" +
                "Итоговая строка: %s%n" +
                "Итоговая строка наоборот: %s%n" +
                "Доля 16-х чисел среди лексем: %s%n" +
                "Сумма 16-х чисел: %s%n",
                tokens, Arrays.toString(hex), timesStr.toString().trim(),
                removed, modified, reversed,
                percent.format(share), money.format(sum));
    }
}


public class Main {
    public static void main(String[] args) {
        try (BufferedReader br = new BufferedReader(new FileReader("PP-Lab-2/input.txt"));
             BufferedWriter bw = new BufferedWriter(new FileWriter("PP-Lab-2/output.txt"))) {
            String text = br.readLine();
            String delimiters = br.readLine();
            if (text == null || delimiters == null) {
                System.out.println("В файле input.txt должно быть две строки");
                return;
            }
            StringProcessor processor = new StringProcessor(text, delimiters);
            processor.process();
            String result = processor.buildResult();
            System.out.print(result);
            bw.write(result);
        } catch (IOException e) {
            System.out.println("Ошибка работы с файлом: " + e.getMessage());
        }
    }
}
