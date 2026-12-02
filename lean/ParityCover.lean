import Mathlib.Data.Fintype.Powerset
import Mathlib.Algebra.BigOperators.Ring.Finset
import Mathlib.Tactic.Linarith
import Mathlib.Tactic.Ring
import Mathlib.Tactic.Positivity

/-! One-sided open-neighbourhood covers of odd binary cubes.
A vertex is the set of coordinates whose bit is one. -/
namespace OddCube
open Finset
variable {n : ℕ}
abbrev Vertex (n : ℕ) := Finset (Fin n)

/-- Flip exactly one coordinate (an open-neighbour step). -/
def flip (i : Fin n) (x : Vertex n) : Vertex n :=
  if i ∈ x then x.erase i else insert i x

@[simp] private theorem mem_flip (j i : Fin n) (x : Vertex n) :
    j ∈ flip i x ↔ if j = i then j ∉ x else j ∈ x := by
  by_cases h : i ∈ x <;> by_cases e : j = i <;> simp_all [flip]

@[simp] theorem flip_flip (i : Fin n) (x : Vertex n) : flip i (flip i x) = x := by
  ext j
  by_cases h : j = i <;> simp [h]

private theorem flip_comm (i j : Fin n) (x : Vertex n) :
    flip i (flip j x) = flip j (flip i x) := by
  ext k
  simp only [mem_flip]
  split_ifs <;> simp_all

/-- True denotes the even-weight half. -/
def evenSide (x : Vertex n) : Bool := decide (x.card % 2 = 0)

@[simp] private theorem evenSide_flip (i : Fin n) (x : Vertex n) :
    evenSide (flip i x) = !(evenSide x) := by
  by_cases hi : i ∈ x
  · have hp := Finset.card_pos.mpr ⟨i, hi⟩
    simp only [evenSide, flip, if_pos hi, Finset.card_erase_of_mem hi]
    by_cases h : x.card % 2 = 0 <;> simp [h] <;> omega
  · simp only [evenSide, flip, if_neg hi, Finset.card_insert_of_notMem hi]
    by_cases h : x.card % 2 = 0 <;> simp [h] <;> omega

def side (n : ℕ) (b : Bool) : Finset (Vertex n) := univ.filter (fun x => evenSide x = b)

@[simp] private theorem mem_side (x : Vertex n) (b : Bool) : x ∈ side n b ↔ evenSide x = b := by
  simp [side]

private theorem flip_sum {R : Type*} [AddCommMonoid R] (i : Fin n) (b : Bool)
    (f : Vertex n → R) : ∑ x ∈ side n b, f (flip i x) = ∑ y ∈ side n (!b), f y := by
  apply Finset.sum_bij' (fun x _ => flip i x) (fun y _ => flip i y)
  · intro x hx; simpa using hx
  · intro y hy; simpa using hy
  · simp
  · simp
  · simp

private theorem card_side (hn : 0 < n) (b : Bool) : (side n b).card = 2^(n-1) := by
  have heq := flip_sum (R := ℕ) (⟨0,hn⟩ : Fin n) b (fun _ => 1)
  simp at heq
  have hdis : Disjoint (side n b) (side n (!b)) := by
    rw [Finset.disjoint_left]
    intro x hx hy
    have h := ((mem_side x b).mp hx).symm.trans ((mem_side x (!b)).mp hy)
    cases b <;> cases h
  have hu : side n b ∪ side n (!b) = univ := by
    ext x
    cases h : evenSide x <;> cases b <;> simp [h]
  have hc := Finset.card_union_of_disjoint hdis
  rw [hu, card_univ, Fintype.card_finset, Fintype.card_fin] at hc
  have hn' : n = n-1+1 := by omega
  nth_rw 1 [hn'] at hc
  rw [pow_succ] at hc
  omega

def adj (f : Vertex n → ℤ) (x : Vertex n) : ℤ := ∑ i : Fin n, f (flip i x)

/-- Count an oriented edge by either endpoint. -/
private theorem edge_sum (b : Bool) (f g : Vertex n → ℤ) :
    ∑ x ∈ side n b, f x * adj g x = ∑ y ∈ side n (!b), adj f y * g y := by
  simp only [adj, mul_sum, sum_mul]
  rw [Finset.sum_comm]
  conv_rhs => rw [Finset.sum_comm]
  apply Finset.sum_congr rfl
  intro i _
  simpa using flip_sum i b (fun y => f (flip i y) * g y)

/-- Away from the support of f, every length-two contribution occurs twice. -/
private theorem two_step_even (f : Vertex n → ℤ) (x : Vertex n) (hx : f x = 0) :
    Even (adj (adj f) x) := by
  let F (i j : Fin n) := f (flip j (flip i x))
  let T (i j : Fin n) := if i < j then F i j else 0
  have hsplit (i j : Fin n) : F i j = T i j + T j i := by
    rcases lt_trichotomy i j with h | h | h
    · simp [T, h, not_lt_of_gt h]
    · subst j; simp [F,T,hx]
    · simp [T,h,not_lt_of_gt h,F,flip_comm i j]
  change Even (∑ i, ∑ j, F i j)
  simp_rw [hsplit, Finset.sum_add_distrib]
  refine ⟨∑ i, ∑ j, T i j, ?_⟩
  congr 1
  rw [Finset.sum_comm]

private theorem sum_ones (s : Finset (Vertex n)) : (∑ _x ∈ s, (1:ℤ)) = s.card := by simp

/-- The integer bound on either parity. The cover uses open neighbourhoods. -/
theorem parity_cover_bound (hn : 3 ≤ n) (hodd : Odd n) (b : Bool) (E : Finset (Vertex n))
    (hE : E ⊆ side n b)
    (cover : ∀ y ∈ side n (!b), ∃ i : Fin n, flip i y ∈ E) :
    2^(n-1) ≤ (n-1) * E.card := by
  classical
  let f (x : Vertex n) : ℤ := if x ∈ E then 1 else 0
  let h (y : Vertex n) : ℤ := adj f y - 1
  have sum_f : ∑ x ∈ side n b, f x = (E.card : ℤ) := by
    simp [f, Finset.inter_eq_right.mpr hE]
  have size_y : ((side n (!b)).card : ℤ) = (2^(n-1) : ℕ) := by
    exact_mod_cast card_side (by omega : 0 < n) (!b)
  have size_x : ((side n b).card : ℤ) = (2^(n-1) : ℕ) := by
    exact_mod_cast card_side (by omega : 0 < n) b
  have nonneg (y) (hy : y ∈ side n (!b)) : 0 ≤ h y := by
    obtain ⟨i,hi⟩ := cover y hy
    have H := Finset.single_le_sum (s := (univ : Finset (Fin n)))
      (f := fun j => f (flip j y)) (fun j _ => by simp [f]; split <;> omega) (mem_univ i)
    change 0 ≤ (∑ j, f (flip j y)) - 1
    have : f (flip i y) = 1 := by simp [f,hi]
    omega
  have total : ∑ y ∈ side n (!b), h y = n * (E.card : ℤ) - (2^(n-1) : ℕ) := by
    have H := edge_sum b f (fun _ => 1)
    simp only [adj, sum_const, Finset.card_univ, Fintype.card_fin, nsmul_eq_mul,
      mul_one, ← Finset.sum_mul] at H
    change ∑ y ∈ side n (!b), (adj f y - 1) = _
    rw [sum_sub_distrib, sum_ones, size_y]
    change _ = ∑ y ∈ side n (!b), adj f y at H
    rw [← H, sum_f, mul_comm]
  have outside (x) (hx : x ∈ side n b) (he : x ∉ E) : 1 ≤ adj h x := by
    have h0 : 0 ≤ adj h x := Finset.sum_nonneg fun i _ =>
      nonneg _ (by simp [(mem_side x b).mp hx])
    have relation : adj h x = adj (adj f) x - n := by
      simp [h,adj,Finset.sum_sub_distrib]
    obtain ⟨a,ha⟩ := two_step_even f x (by simp [f,he])
    obtain ⟨k,hk⟩ := hodd
    omega
  have lo : ∑ x ∈ side n b, (1 - f x) ≤ ∑ x ∈ side n b, (1 - f x) * adj h x := by
    apply Finset.sum_le_sum; intro x hx
    by_cases he : x ∈ E
    · simp [f,he]
    · simpa [f,he] using outside x hx he
  rw [sum_sub_distrib, sum_ones, sum_f, size_x, edge_sum b (fun x => 1 - f x) h] at lo
  have upper : ∑ y ∈ side n (!b), adj (fun x => 1 - f x) y * h y ≤
      ∑ y ∈ side n (!b), ((n : ℤ)-2) * h y := by
    apply Finset.sum_le_sum; intro y hy
    have eq : adj (fun x => 1 - f x) y = (n:ℤ) - (h y + 1) := by
      simp [adj,h,Finset.sum_sub_distrib]
    rw [eq]
    have hp := nonneg y hy
    by_cases hz : h y = 0
    · simp [hz]
    · exact mul_le_mul_of_nonneg_right (by omega) hp
  rw [← Finset.mul_sum,total] at upper
  have hfinal := lo.trans upper
  have hn' : 0 < (n:ℤ)-1 := by omega
  have scaled : ((2^(n-1) : ℕ) : ℤ) * (n-1) ≤ ((n:ℤ)-1) * E.card * (n-1) := by
    nlinarith only [hfinal]
  have small := (le_of_mul_le_mul_right scaled hn')
  have hnCast : ((n-1 : ℕ) : ℤ) = (n:ℤ)-1 := by omega
  exact_mod_cast (hnCast ▸ small : ((2^(n-1) : ℕ) : ℤ) ≤ ((n-1 : ℕ):ℤ) * E.card)

/-- The ceiling form: for positive d, rounding a/d up is (a+d-1)/d. -/
theorem parity_cover_rounded (hn : 3 ≤ n) (hodd : Odd n) (b : Bool) (E : Finset (Vertex n))
    (hE : E ⊆ side n b) (cover : ∀ y ∈ side n (!b), ∃ i : Fin n, flip i y ∈ E) :
    (2^(n-1) + (n-1) - 1) / (n-1) ≤ E.card := by
  have h := parity_cover_bound hn hodd b E hE cover
  apply Nat.le_of_lt_succ
  apply (Nat.div_lt_iff_lt_mul (by omega : 0 < n-1)).2
  rw [Nat.succ_mul, Nat.mul_comm E.card]
  omega

#print axioms parity_cover_bound
#print axioms parity_cover_rounded

end OddCube
