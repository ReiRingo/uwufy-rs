use std::env;
use std::process::ExitCode;

#[inline(always)]
fn byte_is_alpha(b: u8) -> bool {
    return b.is_ascii_alphabetic();
}

fn main() -> ExitCode {
    let args: Vec<String> = env::args().collect();

    if args.len() < 2 {
        println!("Segmentation fauwt (core dumped)");
        return ExitCode::from(1u8);
    }

    let input: &[u8] = args[1].as_bytes();
    let arg1_len: usize = input.len();

    // Just in case, let's allocate it x3 in size (+1)
    let mut buf: Vec<u8> = Vec::with_capacity(arg1_len * 3usize + 1usize);

    {
        // I do not know how to use the Rust for loop, so I am sorry.
        let mut i: usize = 0usize;

        while i < arg1_len {
            let mut c: u8 = input[i];
            let cn = if i + 1 < input.len() { input[i + 1] } else { 0 };

            c += ((c | 0x20u8) == b'l') as u8 * 11u8;
            c += ((c | 0x20u8) == b'r') as u8 * 5u8;

            if rand::random_bool(0.50f64)
                && byte_is_alpha(c)
                && (i == 0 || buf[buf.len() - 1] == b' ')
            {
                buf.push(c);
                buf.push(b'-');
            }

            buf.push(c);

            if ((c | 0x20u8) == b'n') && ((cn | 0x20u8) == b'o') {
                buf.push(cn + 10u8);
            }

            i += 1usize;
        }
    }

    let res = String::from_utf8_lossy(&buf);

    let suffixes = ["uwu~", "^^", "^W^", "hehe~"];

    if rand::random_bool(0.50f64) {
        println!("{} {}", res, suffixes[rand::random_range(..suffixes.len())]);
    } else {
        println!("{}", res);
    }

    return ExitCode::SUCCESS;
}
