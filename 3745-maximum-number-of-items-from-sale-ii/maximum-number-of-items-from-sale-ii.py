from typing import List

class Solution:
    def maximumSaleItems(self, items: List[List[int]], budget: int) -> int:
        n = len(items)
        freq = [0] * (n + 1)
        min_price = float('inf')
        
        for factor, price in items:
            freq[factor] += 1
            if price < min_price:
                min_price = price
                
        mult_count = [0] * (n + 1)
        for v in range(1, n + 1):
            if freq[v] > 0:
                for m in range(v, n + 1, v):
                    mult_count[v] += freq[m]
                    
    
        bundles = []
        for factor, price in items:
            d = mult_count[factor] - 1
            if d > 0 and price < 2 * min_price:
                bundles.append((price, d))
                
        bundles.sort()
        
        total_items = 0
        for price, count in bundles:
            if budget < price:
                break
            take = min(count, budget // price)
            total_items += take * 2
            budget -= take * price
            
        total_items += budget // min_price
        
        return int(total_items)