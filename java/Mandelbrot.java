public class Mandelbrot {
    static int mandel(double cr, double ci, int maxIter) {
        double zr = 0, zi = 0;
        for (int i = 0; i < maxIter; i++) {
            double zr2 = zr * zr, zi2 = zi * zi;
            if (zr2 + zi2 > 4.0) return i;
            zi = 2 * zr * zi + ci;
            zr = zr2 - zi2 + cr;
        }
        return maxIter;
    }

    public static void main(String[] args) {
        int size = args.length > 0 ? Integer.parseInt(args[0]) : 2000;
        int maxIter = args.length > 1 ? Integer.parseInt(args[1]) : 50;
        double xmin = -2.5, xmax = 1.0, ymin = -1.0, ymax = 1.0;
        long start = System.nanoTime();
        int count = 0;
        for (int y = 0; y < size; y++) {
            double cy = ymin + (ymax - ymin) * y / size;
            for (int x = 0; x < size; x++) {
                double cx = xmin + (xmax - xmin) * x / size;
                count += mandel(cx, cy, maxIter);
            }
        }
        double ms = (System.nanoTime() - start) / 1_000_000.0;
        System.out.printf("benchmark=mandelbrot language=java time_ms=%.2f result=%d%n", ms, count);
    }
}
