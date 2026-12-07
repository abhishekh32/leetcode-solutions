class Solution:

  def minimumBuckets(self, hamsters: str) -> int:
    n = len(hamsters)
    buckets = 0
    last_bucket = -2  # Index of the most recently placed food bucket

    for i, ch in enumerate(hamsters):
      if ch == 'H':
        # 1. Already fed by a bucket immediately to the left
        if last_bucket == i - 1:
          continue

        # 2. Greedily place a bucket to the right to potentially cover i + 2
        if i + 1 < n and hamsters[i + 1] == '.':
          buckets += 1
          last_bucket = i + 1
        # 3. Otherwise, place a bucket to the left if available
        elif i > 0 and hamsters[i - 1] == '.':
          buckets += 1
          last_bucket = i - 1
        # 4. Surrounded by hamsters or boundaries on both sides
        else:
          return -1

    return buckets