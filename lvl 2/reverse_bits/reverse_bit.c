unsigned char reverse_bits(unsigned char octet)
{
	unsigned char	revers = 0;
	int i = 0;

	while (i--)
	{
		revers = (revers << 1) | (octet & 1);
		octet >>= 1;
	}
	return (revers);
}
