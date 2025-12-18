# Password Strength Validator

A C-based password strength validator that uses multiple methods to assess password security and implements Argon2id hashing for secure password storage.

## Features

- **Dual Validation Methods**
  - Classic character composition analysis
  - Entropy-based strength calculation
- **Secure Password Hashing** using Argon2id algorithm
- **Real-time Verification** of hashed passwords
- **Cryptographically Secure** salt generation from `/dev/urandom`

## Requirements

- GCC compiler
- libargon2 development library
- Linux/Unix environment (for `/dev/urandom`)

## Installation

### Ubuntu/Debian
```bash
sudo apt-get update
sudo apt-get install gcc libargon2-dev
```

## Usage

Run the program:
```bash
gcc -o password_validator password_validator.c -largon2 -lm
./password_validator
```

Enter a password when prompted. The program will evaluate it using two methods:

## Password Strength Criteria

### Classic Method
- **Strong**: 4+ character types (uppercase, lowercase, digit, special) AND length ≥ 8
- **Moderate**: 3+ character types AND length ≥ 6
- **Weak**: Below moderate criteria

### Entropy Method
- **Strong**: Entropy ≥ 75 bits
- **Moderate**: Entropy < 75 bits

Entropy is calculated as: `length × log₂(character_space_size)`

## Security Features

- **Argon2id Hashing**: Memory-hard algorithm resistant to GPU attacks
- **Random Salt**: 16-byte cryptographically secure salt per password
- **Configurable Parameters**: 
  - Time cost: 2 iterations
  - Memory cost: 64MB
  - Parallelism: 1 thread
  - Hash length: 32 bytes

## Example Outputs

**Strong Password:**
```
Enter your password: Tr0ub4dor&3
Strong Password by the classic method
Strong Password by the entropy method
Password hashed successfully
```

**Weak Password:**
```
Enter your password: password
Weak Password by the classic method
Moderate Password by the entropy method
Password hashed successfully
```

## How It Works

1. **Input Collection**: Securely reads password via `fgets()`
2. **Character Analysis**: Counts uppercase, lowercase, digits, and special characters
3. **Strength Assessment**: Applies both classic and entropy-based methods
4. **Salt Generation**: Creates random 16-byte salt
5. **Hashing**: Applies Argon2id with predefined parameters
6. **Verification**: Confirms hash matches original password

## Limitations

- Requires `/dev/urandom` (Linux/Unix systems only)
- Maximum password length: 99 characters
- Console-based interface only
- No password storage functionality (demonstration only)

## Contributing

Contributions are welcome! Please feel free to submit a Pull Request.

## License

This project is licensed under the MIT License - see the LICENSE file for details.

## Security Notice

This is a demonstration tool for educational purposes. For production use:
- Implement proper password storage (database)
- Add rate limiting for authentication attempts
- Consider using a key derivation service
- Never log or display actual passwords
- Implement secure memory clearing after use

## References

- [Argon2 Specification](https://github.com/P-H-C/phc-winner-argon2)

