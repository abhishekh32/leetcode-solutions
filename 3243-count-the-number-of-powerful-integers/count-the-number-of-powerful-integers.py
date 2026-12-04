class Solution:
    def numberOfPowerfulInt(self, start: int, finish: int, limit: int, s: str) -> int:
        def count_up_to(val: int) -> int:
            if val < 0:
                return 0
            num = str(val)
            n = len(num)
            m = len(s)
            if n < m:
                return 0

            prefix_len = n - m
            total = 0
            tight = True

            for i in range(prefix_len):
                digit = int(num[i])
                upper = min(limit, digit - 1)
                if upper >= 0:
                    rem = prefix_len - i - 1
                    total += (upper + 1) * ((limit + 1) ** rem)

                if digit > limit:
                    tight = False
                    break

            if tight and num[prefix_len:] >= s:
                total += 1

            return total

        return count_up_to(finish) - count_up_to(start - 1)