import gzip, json, math, re
import pandas as pd, numpy as np

CSV='/mnt/user-data/uploads/PS_2026_12_06_21_08_23.csv'
AST='/mnt/user-data/uploads/astorb_dat.gz'
PC_TO_LY=3.26156

def nn(x, nd=4):
    if x is None or (isinstance(x,float) and math.isnan(x)): return None
    return round(float(x), nd)

# ---------- planets & stars (NASA Exoplanet Archive, Planetary Systems table) ----------
df=pd.read_csv(CSV,comment='#',low_memory=False)
d=df[df.default_flag==1].copy()

def coalesce(sub):
    sub=sub.sort_values('default_flag',ascending=False)
    return sub.bfill().iloc[0] if len(sub) else None
planet_picks=["Kepler-452 b","TRAPPIST-1 e","Proxima Cen b","51 Peg b","HD 209458 b","55 Cnc e",
 "Kepler-186 f","TOI-700 d","LHS 1140 b","WASP-12 b","Kepler-22 b","GJ 1214 b","Kepler-10 b",
 "tau Cet f","eps Eri b","K2-18 b","TRAPPIST-1 b","Kepler-16 b","HD 189733 b","WASP-121 b"]
def prow(r):
    return dict(name=r.pl_name, host=r.hostname, parameter_set=int(r.default_flag),
        num_stars=nn(r.sy_snum,0), num_planets=nn(r.sy_pnum,0),
        radius_earth=nn(r.pl_rade), mass_earth=nn(r.pl_bmasse), orbital_period_days=nn(r.pl_orbper),
        semi_major_axis_au=nn(r.pl_orbsmax,5), equilibrium_temperature_k=nn(r.pl_eqt,1),
        eccentricity=nn(r.pl_orbeccen), discovery_method=r.discoverymethod, discovery_year=nn(r.disc_year,0),
        light_years=nn(r.sy_dist*PC_TO_LY,2) if pd.notna(r.sy_dist) else None, visual_magnitude=nn(r.sy_vmag,2))
planets=[]; missing=[]
for n in planet_picks:
    x=df[df.pl_name==n]
    if not len(x): missing.append(n); continue
    r=coalesce(x); p=prow(r)
    if p['equilibrium_temperature_k'] is None and pd.notna(r.st_teff) and pd.notna(r.st_rad) and pd.notna(r.pl_orbsmax):
        p['equilibrium_temperature_k']=round(r.st_teff*math.sqrt(r.st_rad*0.00465047/(2*r.pl_orbsmax))*0.7**0.25,1)
        p['equilibrium_temperature_estimated']=True
    planets.append(p)

# stars: host stars, one row per host
h=pd.DataFrame({k:coalesce(g) for k,g in df.groupby('hostname')}).T
def srow(name, hostkey=None, ly=None, vmag=None, note=None):
    k=hostkey or name
    r=h.loc[k] if k in h.index else None
    o=dict(name=name, parameter_set=1 if r is not None else None,
        num_planets=nn(r.sy_pnum,0) if r is not None else None,
        num_stars=nn(r.sy_snum,0) if r is not None else None,
        mass_solar=nn(r.st_mass) if r is not None else None,
        radius_solar=nn(r.st_rad) if r is not None else None,
        temperature_k=nn(r.st_teff,0) if r is not None else None,
        spectral_type=(r.st_spectype if r is not None and pd.notna(r.st_spectype) else None),
        light_years=ly if ly is not None else (nn(r.sy_dist*PC_TO_LY,2) if r is not None and pd.notna(r.sy_dist) else None),
        visual_magnitude=vmag if vmag is not None else (nn(r.sy_vmag,2) if r is not None else None))
    if note: o['note']=note
    return o
stars=[{"name":"Sun","parameter_set":1,"num_planets":8,"num_stars":1,"mass_solar":1.0,"radius_solar":1.0,
        "temperature_k":5772,"spectral_type":"G2V","light_years":0.0,"visual_magnitude":-26.74,
        "note":"IAU nominal solar values; not from the uploaded files"}]
# NASA Target Star Catalog (page 1, as fetched): ly + Vmag from NASA, physical params from the archive CSV when the host is in it
nasa=[("Toliman",None,4.3,1.4),("Rigil Kentaurus",None,4.3,0.0),("GJ 411",None,8.3,7.4),
      ("Epsilon Eridani","eps Eri",10.5,3.7),("GJ 887",None,10.7,7.3),("61 Cygni A",None,11.4,5.2),
      ("61 Cygni B",None,11.4,6.0),("Tau Ceti","tau Cet",11.9,3.5),("Epsilon Indi A","eps Ind A",11.9,4.7)]
for nm,key,ly,vm in nasa:
    s=srow(nm,key,ly,vm); s['source']='NASA Target Star Catalog'+(' + NASA Exoplanet Archive' if s['mass_solar'] is not None or s['temperature_k'] is not None else ''); stars.append(s)
for k in ["TRAPPIST-1","Proxima Cen","Kepler-186","55 Cnc","HD 209458","51 Peg","Kepler-452","TOI-700","LHS 1140","WASP-12","Kepler-16","HD 189733"]:
    if k in h.index:
        s=srow(k); s['source']='NASA Exoplanet Archive'; stars.append(s)
    else: missing.append('star:'+k)

# ---------- asteroids (Lowell astorb) ----------
want={1:"Ceres",2:"Pallas",3:"Juno",4:"Vesta",10:"Hygiea",16:"Psyche",433:"Eros",617:"Patroclus",
 2001:"Einstein",2709:"Sagan",6469:"Armstrong",6471:"Collins",7672:"Hawking",99942:"Apophis",
 101955:"Bennu",162173:"Ryugu",25143:"Itokawa",20000:"Varuna",1221:"Amor",3200:"Phaethon"}
RHO=2000.0  # kg/m3 generic assumption
def arow(line):
    num=int(line[0:7]); name=line[7:25].strip()
    H=float(line[42:47]); dia=float(line[59:64].strip() or 0); tax=line[65:69].strip()
    t=line[110:].split()  # epoch, M, w, node, i, e, a, ...
    # robust: locate epoch (8 digits) then fields
    m=re.search(r'\s(\d{8})\s+([\d.]+)\s+([\d.]+)\s+([\d.]+)\s+([\d.]+)\s+([\d.]+)\s+([\d.]+)',line)
    epoch,M,w,node,inc,e,a=m.groups(); a=float(a); e=float(e); inc=float(inc)
    est=False
    if dia<=0:
        dia=1329/math.sqrt(0.15)*10**(-H/5); est=True   # assumes albedo 0.15
    mass=RHO*(4/3)*math.pi*(dia*500)**3
    P=a**1.5*365.25
    teq=278.0/math.sqrt(a)*(1-0.1)**0.25
    return dict(number=num,name=name or f"({num})",taxonomic_class=tax or None,
        num_planets=0,num_stars=1,parameter_set=1,
        absolute_magnitude=H,diameter_km=round(dia,3),diameter_estimated=est,
        radius_km=round(dia/2,3),mass_kg=float(f"{mass:.3e}"),
        orbital_period_days=round(P,2),semi_major_axis_au=round(a,5),eccentricity=round(e,5),
        inclination_deg=round(inc,3),equilibrium_temperature_k=round(teq,1),
        source='Lowell astorb (orbit, H, IRAS diameter); mass/Teq are estimates')
asts={}; allA=[]
with gzip.open(AST,'rt',errors='replace') as f:
    for line in f:
        try: n=int(line[0:7])
        except: continue
        if n in want: asts[n]=arow(line)
        if len(allA)<2_000_000:
            try:
                m=re.search(r'\s(\d{8})\s+([\d.]+)\s+([\d.]+)\s+([\d.]+)\s+([\d.]+)\s+([\d.]+)\s+([\d.]+)',line)
                if m: allA.append((float(line[42:47]),float(m.group(7)),float(m.group(6))))
            except: pass
asteroids=[asts[k] for k in want if k in asts]
missing+= ['asteroid:%d'%k for k in want if k not in asts]

# ---------- slider ranges (1st–99th percentile of full datasets) ----------
def rng(s):
    s=pd.Series(s).dropna(); s=s[s>0] if (s>0).any() else s
    return dict(n=int(len(s)),min=float(s.min()),p01=float(s.quantile(.01)),median=float(s.median()),p99=float(s.quantile(.99)),max=float(s.max()))
A=pd.DataFrame(allA,columns=['H','a','e'])
ranges=dict(
 planet=dict(radius_earth=rng(d.pl_rade),mass_earth=rng(d.pl_bmasse),orbital_period_days=rng(d.pl_orbper),
             semi_major_axis_au=rng(d.pl_orbsmax),equilibrium_temperature_k=rng(d.pl_eqt)),
 star=dict(mass_solar=rng(h.st_mass),radius_solar=rng(h.st_rad),temperature_k=rng(h.st_teff)),
 asteroid=dict(semi_major_axis_au=rng(A.a),eccentricity=rng(A.e[A.e>0]),absolute_magnitude=rng(A.H)))


# ---- astronomical-unit conversions (IAU nominal values) ----
AU_KM=149597870.7; LY_AU=63241.077; PC_LY=3.26156
M_EARTH=5.9722e24; M_JUP=1.89813e27; M_SUN=1.98841e30      # kg
R_EARTH=6371.0; R_JUP=71492.0; R_SUN=695700.0              # km
def sci(x): return float(f"{x:.4e}")
for p in planets:
    if p['mass_earth'] is not None: p['mass_jupiter']=sci(p['mass_earth']*M_EARTH/M_JUP)
    if p['radius_earth'] is not None: p['radius_jupiter']=sci(p['radius_earth']*R_EARTH/R_JUP)
    if p['light_years'] is not None:
        p['parsecs']=round(p['light_years']/PC_LY,3); p['distance_au']=sci(p['light_years']*LY_AU)
for st in stars:
    if st['light_years'] is not None:
        st['parsecs']=round(st['light_years']/PC_LY,3); st['distance_au']=sci(st['light_years']*LY_AU)
    if st['mass_solar'] is not None: st['mass_jupiter']=sci(st['mass_solar']*M_SUN/M_JUP)
    if st['radius_solar'] is not None: st['radius_au']=sci(st['radius_solar']*R_SUN/AU_KM)
for a in asteroids:   # estimates re-expressed relative to reference bodies
    a['mass_earth']=sci(a['mass_kg']/M_EARTH); a['mass_solar']=sci(a['mass_kg']/M_SUN)
    a['radius_earth']=sci(a['radius_km']/R_EARTH); a['radius_au']=sci(a['radius_km']/AU_KM)
    a['orbital_period_years']=round(a['orbital_period_days']/365.25,3)

out=dict(_meta=dict(generated='2026-12-07',
  sources=dict(planets_and_host_stars='NASA Exoplanet Archive Planetary Systems table, PS_2026_12_06_21_08_23.csv (default parameter set rows)',
   star_distance_and_vmag='NASA Target Star Catalog (science.nasa.gov), page 1',
   asteroids='Lowell astorb.dat (astorb_dat.gz), %d objects; names cross-checked against spacereference.org'%len(allA)),
  units=dict(planet='Earth (and Jupiter) radii/masses, days, AU, K; distance in ly, pc, AU',star='solar masses/radii, K (effective temp); distance in ly, pc, AU',asteroid='AU for orbit; mass/radius estimates in kg/km and relative to Earth and Sun'),constants=dict(AU_km=149597870.7,ly_AU=63241.077,pc_ly=3.26156,M_earth_kg=5.9722e24,M_jup_kg=1.89813e27,M_sun_kg=1.98841e30,R_earth_km=6371.0,R_jup_km=71492.0,R_sun_km=695700.0),
  not_found=missing),
 ranges=ranges,planets=planets,stars=stars,asteroids=asteroids)
json.dump(out,open('/mnt/user-data/outputs/presets.json','w'),indent=1)
print(len(planets),len(stars),len(asteroids),'missing:',missing)
print(json.dumps(ranges['planet'],indent=0)[:600])
for a in asteroids[:6]: print(a['name'],a['diameter_km'],a['diameter_estimated'],a['semi_major_axis_au'],a['mass_kg'])
