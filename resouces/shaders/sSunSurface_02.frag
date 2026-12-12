// Signed distance drawing methods 
#ifdef GL_ES
precision mediump float;
#endif

in vec4 vert_pos;

uniform vec2 iResolution;
uniform vec3 iShaderColor;
uniform vec2 iObjectPos;
uniform float iObjectRadius;
uniform vec2 iViewCenter;
uniform vec2 iViewSize;
uniform float iTime;

mat3 m = mat3( 0.00, 0.80, 0.60, -0.80, 0.36, -0.48, -0.60, -0.48, 0.64 );
float hash( float n ) { return fract(sin(n)*43758.5453);}

float noise(vec3 x )
{
    vec3 p = floor(x);
    vec3 f = fract(x);

    f = f*f*(3.0-2.0*f);

    float n = p.x + p.y*57.0 + 113.0*p.z;

    float res = mix(mix(mix( hash(n+  0.0), hash(n+  1.0),f.x),
                        mix( hash(n+ 57.0), hash(n+ 58.0),f.x),f.y),
                    mix(mix( hash(n+113.0), hash(n+114.0),f.x),
                        mix( hash(n+170.0), hash(n+171.0),f.x),f.y),f.z);
    return res;
}

float mynoise ( vec3 p)
{
	// return noise(p);
	 return .5+.5*sin(50.*noise(p));
}
float myfbm( vec3 p )
{
   float f = 0.5000*noise( p ); p = m*p*2.02;
    f += 0.2500*noise( p ); p = m*p*2.03;
    f += 0.1250*noise( p ); p = m*p*2.01;
    f += 0.0625*noise( p ); p = m*p*2.05;
    f += 0.0625/2.*noise( p ); p = m*p*2.02;
    f += 0.0625/4.*noise( p );
    return f;
}

vec4 mainImage(vec4 fragColor,vec4 fragCoord){
    // Convert from screen coordinates to world coordinates
    vec2 screenUv = fragCoord.xy / iResolution.xy;
    // Account for view transformation using view center and view size
    vec2 worldPos = vec2(iViewCenter.x, -iViewCenter.y) + (screenUv - 0.5) * iViewSize;
    // Vector from object center to current pixel
    vec2 toPixel = 2.0 * (worldPos - vec2(iObjectPos.x + iObjectRadius,-iObjectPos.y - iObjectRadius));
    float distToCenter = length(toPixel);
    vec2 normalizedPos = toPixel / iObjectRadius;

    vec3 p = 16.*vec3(screenUv,0.)+iTime/4.;
    float x = myfbm(p);

    vec2 offset = vec2(cos(iTime), sin(iTime));
   // vec3 light_color = vec3(0.1, 0.5, 0.95);
    vec3 light_color = iShaderColor;
    float light = 0.1 / distance(normalize(normalizedPos), normalizedPos);

    light/=x;
  //  if(length(normalizedPos) < 0.5)
       // light *= 0.1 / distance(normalize(normalizedPos-offset), normalizedPos-offset);

    fragColor = vec4(light*light_color, 1.0);

    if(length(normalizedPos) > 1.0){
        float luminance = dot(fragColor.rgb, vec3(0.11, 0.1, 0.1));
        fragColor.a = luminance;
    }
 
    return fragColor;
}

void main(){
    // this used coz SFML propetryes use it
    gl_FragColor=mainImage(gl_FragColor,gl_FragCoord);
}