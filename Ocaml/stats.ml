(* stats.ml
   Functional program to compute mean, median, and mode in OCaml.
   No external libraries, only standard List module.
   Run: ocaml stats.ml -- 1 2 2 3 5 5 5 8
*)

(* Mean *)
let mean lst =
  let sum = List.fold_left ( + ) 0 lst in
  float_of_int sum /. float_of_int (List.length lst)

(* Median *)
let median lst =
  let sorted = List.sort compare lst in
  let n = List.length sorted in
  if n = 0 then failwith "empty list"
  else if n mod 2 = 1 then
    float_of_int (List.nth sorted (n / 2))
  else
    let a = List.nth sorted (n / 2 - 1) in
    let b = List.nth sorted (n / 2) in
    (float_of_int (a + b)) /. 2.0

(* Mode (may return multiple values) *)
let mode lst =
  let counts =
    List.fold_left
      (fun acc x ->
        let count = try List.assoc x acc with Not_found -> 0 in
        (x, count + 1) :: List.remove_assoc x acc)
      [] lst
  in
  let max_count =
    List.fold_left (fun acc (_, c) -> max acc c) 0 counts
  in
  List.map fst (List.filter (fun (_, c) -> c = max_count) counts)

(* Helper: drop args until we see "--" *)
let rec drop_until_marker = function
  | [] -> []
  | "--" :: rest -> rest
  | _ :: rest -> drop_until_marker rest

(* Main entry point *)
let () =
  let args = Array.to_list Sys.argv |> List.tl in
  let numbers =
    drop_until_marker args
    |> List.map int_of_string
  in
  Printf.printf "Mean: %.2f\n" (mean numbers);
  Printf.printf "Median: %.2f\n" (median numbers);
  let modes = mode numbers in
  Printf.printf "Mode: %s\n"
    (String.concat ", " (List.map string_of_int modes))
