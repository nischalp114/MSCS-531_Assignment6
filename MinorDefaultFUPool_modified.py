# MinorDefaultFUPool_modified.py - illustrative snippet only
# Example FloatSimdFU design points where opLat + issueLat = 7
FloatSimdFUOptions = [
    # opLat, issueLat
    (1, 6),
    (2, 5),
    (3, 4),
    (4, 3),
    (5, 2),
    (6, 1),
]

# In real gem5 MinorDefaultFUPool, FloatSimdFU entries might look like:
# MinorFU(
#     opLat=3,
#     issueLat=4,
#     count=2,
#     opClass=[SimdFloatAdd, SimdFloatSub, SimdFloatMult, SimdFloatDiv]
# )
