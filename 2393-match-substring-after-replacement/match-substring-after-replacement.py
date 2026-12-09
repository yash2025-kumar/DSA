class Solution:
    def matchReplacement(self, s: str, sub: str, mappings: list[list[str]]) -> bool:
        replacement_map = defaultdict(set)
        for old_char, new_char in mappings:
            replacement_map[old_char].add(new_char)

        for start_idx in range(len(s) - len(sub) + 1):
            candidate = s[start_idx : start_idx + len(sub)]

            is_match = True
            for char_in_s, char_in_sub in zip(candidate, sub):
                if not(char_in_s == char_in_sub or char_in_s in replacement_map[char_in_sub]):
                    is_match = False
                    break

            if is_match:
                return True

        return False