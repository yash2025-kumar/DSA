import java.util.ArrayDeque;
import java.util.Deque;

class Solution {
    public long subArrayRanges(int[] nums) {
        int n = nums.length;
        long totalSum = 0;
        Deque<Integer> stack = new ArrayDeque<>();

        // 1. Add contribution of each element as the MAXIMUM
        for (int i = 0; i <= n; i++) {
            while (!stack.isEmpty() && (i == n || nums[stack.peek()] < nums[i])) {
                int mid = stack.pop();
                int left = stack.isEmpty() ? -1 : stack.peek();
                totalSum += (long) nums[mid] * (mid - left) * (i - mid);
            }
            stack.push(i);
        }

        stack.clear();

        // 2. Subtract contribution of each element as the MINIMUM
        for (int i = 0; i <= n; i++) {
            while (!stack.isEmpty() && (i == n || nums[stack.peek()] > nums[i])) {
                int mid = stack.pop();
                int left = stack.isEmpty() ? -1 : stack.peek();
                totalSum -= (long) nums[mid] * (mid - left) * (i - mid);
            }
            stack.push(i);
        }

        return totalSum;
    }
}
