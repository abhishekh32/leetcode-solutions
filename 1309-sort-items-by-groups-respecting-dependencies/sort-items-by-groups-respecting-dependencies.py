from collections import deque, defaultdict
from typing import List

class Solution:
    def sortItems(self, n: int, m: int, group: List[int], beforeItems: List[List[int]]) -> List[int]:
        # 1. Assign unique group IDs to items with group[i] == -1
        num_groups = m
        for i in range(n):
            if group[i] == -1:
                group[i] = num_groups
                num_groups += 1

        # 2. Build item-level and group-level graphs
        item_adj = [[] for _ in range(n)]
        item_indegree = [0] * n

        group_adj = [[] for _ in range(num_groups)]
        group_indegree = [0] * num_groups

        for curr in range(n):
            curr_group = group[curr]
            for prev in beforeItems[curr]:
                item_adj[prev].append(curr)
                item_indegree[curr] += 1

                prev_group = group[prev]
                if prev_group != curr_group:
                    group_adj[prev_group].append(curr_group)
                    group_indegree[curr_group] += 1

        # 3. Helper for Kahn's topological sort
        def topo_sort(adj: List[List[int]], indegree: List[int]) -> List[int]:
            queue = deque(node for node, deg in enumerate(indegree) if deg == 0)
            order = []
            while queue:
                u = queue.popleft()
                order.append(u)
                for v in adj[u]:
                    indegree[v] -= 1
                    if indegree[v] == 0:
                        queue.append(v)
            return order if len(order) == len(indegree) else []

        item_order = topo_sort(item_adj, item_indegree)
        if not item_order:
            return []

        group_order = topo_sort(group_adj, group_indegree)
        if not group_order:
            return []

        # 4. Group sorted items by their group ID, then concatenate by group_order
        grouped_items = defaultdict(list)
        for item in item_order:
            grouped_items[group[item]].append(item)

        result = []
        for g in group_order:
            result.extend(grouped_items[g])

        return result