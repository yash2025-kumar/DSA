class Solution {
    public long appealSum(String s) {
        long totalAppeal = 0;
        int n = s.length();

        int[] lastSeen = new int[26];
        Arrays.fill(lastSeen, -1);

        for(int i=0; i<n; i++) {
            int charIdx = s.charAt(i) - 'a';

            long contribution = (long) (i - lastSeen[charIdx]) * (n - i);
            totalAppeal += contribution;

            lastSeen[charIdx] = i;
        }

        return totalAppeal;
    }
}