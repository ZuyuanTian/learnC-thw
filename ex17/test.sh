(
    set -e

    program="./${1:-ex17}"

    case "$program" in
        ./ex17|./ex17_gconn) ;;
        *)
            echo "use：bash test.sh [ex17|ex17_gconn]"
            exit 1
            ;;
    esac

    db="test_10users.data"

    if [ -e "$db" ]; then
        echo "file exist：$db，please remove it first."
        exit 1
    fi

    $program "$db" c 10 128

    $program "$db" s 0  12 "Alice Chen"  "alice@example.com"
    $program "$db" s 1  25 "Bob Wang"    "bob@example.com"
    $program "$db" s 2  30 "Carol Li"    "carol@example.com"
    $program "$db" s 3  35 "David Zhang" "david@example.com"
    $program "$db" s 4  40 "Emma Liu"    "emma@example.com"
    $program "$db" s 5  45 "Frank Zhao"  "frank@example.com"
    $program "$db" s 6  25 "Grace Wu"    "grace@example.com"
    $program "$db" s 7  55 "Henry Zhou"  "henry@example.com"
    $program "$db" s 8  60 "Ivy Sun"     "ivy@example.com"
    $program "$db" s 9  65 "Jack Lin"    "jack@example.com"

    echo "--- list all users ---"
    $program "$db" l

    echo "--- get each user ---"
    for id in {0..9}; do
        $program "$db" g "$id"
    done

    echo "--- find users ---"
    for name in "Alice Chen" "Bob Wang" "Carol Li" "David Zhang" "Emma Liu" \
    "Frank Zhao" "Grace Wu" "Henry Zhou" "Ivy Sun" "Jack Lin"; do
        $program "$db" f "$name"
    done

    echo "--- find users by age ---"
    for age in 12 25 30 35 40 45 55
    do
        $program "$db" f "$age"
    done
)